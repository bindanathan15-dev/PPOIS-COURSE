#include "gtest_compat.h"
#include "core/Constants.h"
#include "core/CorePeople.h"
#include "exceptions/SportsClubException.h"
#include "facilities/FacilitiesEquipment.h"
#include "finance/FinanceSubscriptions.h"
#include "health/HealthCompetitions.h"
#include "services/ServicesAnalytics.h"
#include "training/TrainingSchedule.h"

TEST(CorePeopleTest, MemberWalletAndStaffOperations) {
    ClubMember member(1, "Ivan Petrov", 25, "+375291111111", "Standard", 100.0);
    EXPECT_TRUE(member.isAdult());
    member.updateContactPhone("+375292222222");
    EXPECT_THROW(member.updateContactPhone(""), SportsClubException);
    member.topUpWallet(50.0);
    EXPECT_THROW(member.topUpWallet(-10.0), InsufficientFundsException);
    member.deductFromWallet(30.0);
    EXPECT_DOUBLE_EQ(member.getWalletBalance(), 120.0);
    member.upgradeMembershipLevel("VIP");
    EXPECT_EQ(member.getMembershipLevel(), "VIP");
    EXPECT_THROW(member.upgradeMembershipLevel(""), SportsClubException);

    LoyaltyAccount loyalty(1, 1, 0);
    Receptionist rec(2, "Anna Kim", 24, "+375293333333", "Morning", 1);
    rec.checkInMember(member, &loyalty);
    EXPECT_EQ(member.getVisitsCount(), 1);
    EXPECT_EQ(loyalty.getPointsBalance(), SportsClubConstants::POINTS_PER_VISIT);

    PersonalTrainer pt(3, "Alex Coach", 30, "+375294444444", "Strength", 6, 40.0, 2);
    EXPECT_TRUE(pt.isSeniorCoach());
    pt.setDutyAvailability(true);
    EXPECT_TRUE(pt.isAvailable());
    pt.assignNewClient(member);
    WorkoutPlan plan = pt.createCustomPlan(10, "Strength");
    EXPECT_EQ(plan.getExerciseCount(), 0);
    pt.releaseClient();

    GroupCoach gc(5, "Maria Group", 27, "+375296666666", "Yoga", 20);
    TrainingZone smallZone(1, "Studio", 10);
    TrainingZone bigZone(2, "Arena", 25);
    EXPECT_FALSE(gc.canLeadZone(smallZone));
    EXPECT_TRUE(gc.canLeadZone(bigZone));
    gc.logCompletedGroupClass();

    Manager mgr(4, "Boss", 40, "+375295555555", "Ops", 5000.0);
    ClubBudget budget(2026, 20000.0, 2000.0);
    EXPECT_TRUE(mgr.approveExpense(budget, 1000.0, "New weights"));
    EXPECT_FALSE(mgr.approveExpense(budget, 9000.0, "Too expensive"));
    EXPECT_GT(mgr.calculateStaffBonus(pt, 10), 0.0);
    mgr.registerSubordinate();
}

TEST(CorePeopleTest, ExceptionsAndSpecialists) {
    EXPECT_THROW(Person(1, "", 20, "123"), SportsClubException);
    EXPECT_THROW(Person(1, "John", -5, "123"), SportsClubException);
    ClubMember member(1, "Test User", 22, "123", "Basic", 10.0);
    EXPECT_THROW(member.deductFromWallet(50.0), InsufficientFundsException);

    PersonalTrainer pt(2, "Coach", 28, "123", "Cardio", 2, 20.0, 1);
    pt.assignNewClient(member);
    EXPECT_THROW(pt.assignNewClient(member), TrainerUnavailableException);
    pt.setDutyAvailability(false);
    EXPECT_THROW(pt.assignNewClient(member), TrainerUnavailableException);

    Nutritionist nutri(3, "Dr. Food", 34, "123", "Board", 60.0);
    NutritionPlan diet = nutri.buildNutritionPlan(1, member, 1800);
    EXPECT_TRUE(diet.isWeightLossPlan());
    diet.adjustCalories(300);
    EXPECT_FALSE(diet.isWeightLossPlan());
    EXPECT_THROW(diet.adjustCalories(-1200), SportsClubException);
    EXPECT_GT(nutri.calculateDailyProteinGrams(80.0, true), 100.0);
    EXPECT_GT(nutri.calculateDailyProteinGrams(80.0, false), 50.0);

    Cleaner cleaner(4, "Clean Staff", 29, "123", "Hall A");
    TrainingZone zone(1, "Main Hall", 30);
    cleaner.sanitizeZone(zone);
    cleaner.reportEquipmentIssue(5, "Broken cable");
    EXPECT_THROW(cleaner.reportEquipmentIssue(-1, ""), SportsClubException);
}

TEST(FinanceSubscriptionsTest, PlansInvoicesPaymentsAndBudget) {
    EXPECT_THROW(MembershipPlan(1, "Bad", -1, 10.0), SportsClubException);
    MembershipPlan plan(1, "Annual Gold", 365, 100.0);
    EXPECT_EQ(plan.getPlanId(), 1);
    EXPECT_TRUE(plan.isLongTermPlan());
    EXPECT_DOUBLE_EQ(plan.calculateAdjustedPrice(true), 150.0);
    EXPECT_DOUBLE_EQ(plan.calculateAdjustedPrice(false), 100.0);

    DiscountPolicy policy(1, 30.0, true);
    EXPECT_DOUBLE_EQ(policy.applyPercentageDiscount(100.0, 20.0), 80.0);
    EXPECT_DOUBLE_EQ(policy.applyPercentageDiscount(100.0, 50.0), 70.0);
    LoyaltyAccount loyalty(1, 1, 100);
    EXPECT_DOUBLE_EQ(policy.computeLoyaltyRebate(loyalty), 50.0);
    loyalty.redeemPoints(40);
    EXPECT_THROW(loyalty.redeemPoints(200), InsufficientFundsException);

    EXPECT_THROW(PromoCode("", 10.0, 1), InvalidPromoCodeException);
    PromoCode promo("SAVE10", 10.0, 1);
    Invoice inv(1, 1, 100.0, 0.20);
    inv.applyPromo(promo);
    EXPECT_THROW(promo.redeem(), InvalidPromoCodeException);
    promo.deactivate();

    BankCard card("4111-XXXX", "Ivan Petrov", 500.0);
    CashRegister reg(1, 100.0);
    EXPECT_DOUBLE_EQ(reg.getCurrentBalance(), 100.0);
    EXPECT_THROW(reg.recordIncomingFunds(-5.0), InsufficientFundsException);
    Payment pay(1, 0.0, "Card");
    pay.executeCardPayment(card, inv, reg);
    EXPECT_TRUE(inv.isPaid());
    pay.refundPayment(reg);
    EXPECT_THROW(pay.refundPayment(reg), SportsClubException);
    EXPECT_THROW(reg.dispenseRefund(9999.0), InsufficientFundsException);
    EXPECT_GT(reg.closeDailyShift(), 0.0);
    card.blockCard();
    EXPECT_THROW(card.authorizeCharge(10.0), UnauthorizedAccessException);

    Subscription sub(1, 1, plan);
    EXPECT_TRUE(sub.isValidForEntry());
    sub.freeze(10);
    EXPECT_THROW(sub.isValidForEntry(), FrozenSubscriptionException);
    EXPECT_THROW(sub.freeze(50), FrozenSubscriptionException);
    sub.unfreeze();
    sub.renew(plan);

    SalarySlip slip(1, 3, 1500.0, 200.0);
    slip.addBonus(100.0);
    EXPECT_DOUBLE_EQ(slip.calculateNetSalary(0.10), 1620.0);

    ClubBudget budget(2026, 5000.0, 1000.0);
    budget.depositRevenue(1000.0);
    EXPECT_DOUBLE_EQ(budget.getTotalFunds(), 6000.0);
    EXPECT_THROW(budget.allocateExpense(5500.0), InsufficientFundsException);
}

TEST(FacilitiesEquipmentTest, ZonesLockersMachinesAndTickets) {
    SportsClub club(1, "Olympia", "Minsk");
    club.registerMemberEnrollment();
    EXPECT_GT(club.calculateUtilizationIndex(100), 0.0);
    EXPECT_DOUBLE_EQ(club.calculateUtilizationIndex(0), 0.0);
    club.removeMemberEnrollment();

    GymHall hall(1, "Iron Hall", 2, 4, 200.0);
    EXPECT_EQ(hall.getMaxCapacity(), 2);
    hall.setAirConditioning(true);
    EXPECT_DOUBLE_EQ(hall.calculateSpacePerMember(), 100.0);
    hall.admitPerson();
    hall.admitPerson();
    EXPECT_THROW(hall.admitPerson(), CapacityExceededException);
    hall.releasePerson();

    SwimmingPool pool(2, "Olympic Pool", 20, 8, 27.0);
    pool.adjustWaterTemperature(28.0);
    EXPECT_THROW(pool.adjustWaterTemperature(45.0), SportsClubException);
    EXPECT_TRUE(pool.isWaterChemistrySafe());

    BoxingRing ring(3, "Pro Ring", "6x6m", true);
    EXPECT_TRUE(ring.canHostOfficialMatch());
    ring.recordRounds(5);

    Locker locker(10, true);
    locker.occupy(1);
    EXPECT_TRUE(locker.isOccupied());
    EXPECT_THROW(locker.occupy(2), LockerUnavailableException);
    locker.release();
    locker.resetLock();

    Cleaner cleaner(9, "Sam", 30, "123", "Lockers");
    LockerRoom room(1, "Men", 60);
    room.requestSanitation(cleaner);
    EXPECT_TRUE(room.isLargeFacility());
    EXPECT_DOUBLE_EQ(room.calculateOccupancyRate(30), 50.0);
    EXPECT_DOUBLE_EQ(room.calculateOccupancyRate(0), 0.0);

    CardioMachine treadmill(1, "RunPro", "Treadmill", 22);
    treadmill.logUsage(2);
    treadmill.recordCardioRun(5.0, 30);
    EXPECT_GT(treadmill.estimateCaloriesBurned(5.0), 0.0);
    treadmill.markOutOfOrder();
    EXPECT_THROW(treadmill.logUsage(1), EquipmentOutOfOrderException);
    EXPECT_THROW(treadmill.recordCardioRun(2.0, 10), EquipmentOutOfOrderException);

    ClubBudget budget(2026, 5000.0, 500.0);
    MaintenanceTicket ticket(1, 1, 150.0);
    ticket.addPartsCost(50.0);
    ticket.resolveWithBudget(budget, treadmill);
    EXPECT_TRUE(ticket.isResolved());
    EXPECT_TRUE(treadmill.isOperational());
}

TEST(TrainingHealthServicesTest, SessionsCompetitionsAndTurnstile) {
    ClubMember member(1, "Dmitry", 23, "123", "VIP", 300.0);
    Trainer trainer(2, "Coach", 30, "123", "Boxing", 5, 40.0);

    Exercise ex(1, "Bench Press", 4, 8);
    ex.updateVolume(5, 8);
    EXPECT_THROW(ex.updateVolume(0, 5), SportsClubException);
    WorkoutPlan plan(1, "Coach", "Power");
    plan.addExercise(ex);
    EXPECT_EQ(plan.calculatePlanTotalReps(), 40);

    GroupClass gc(1, "HIIT", 45, 1, "Advanced");
    EXPECT_GT(gc.estimateSessionCalories(), 0.0);
    gc.enrollMember(member);
    EXPECT_THROW(gc.enrollMember(member), CapacityExceededException);
    EXPECT_EQ(gc.getAvailableSpots(), 0);
    Booking booking(1, 1, 1);
    booking.confirm();
    EXPECT_TRUE(booking.isConfirmed());
    booking.cancel(gc);
    EXPECT_FALSE(booking.isConfirmed());

    LoyaltyAccount loyalty(2, 1, 10);
    AttendanceRecord att(1, 1, 1);
    att.rewardAttendance(loyalty);

    PersonalSession ps(2, "1-on-1 Boxing", 60, 1, trainer);
    ps.settleSessionPayment(member);
    ps.completeSession();
    EXPECT_TRUE(ps.isCompleted());

    Schedule sched(1, 2);
    EXPECT_THROW(TimeSlot(1, 15, 10), ScheduleConflictException);
    TimeSlot s1(1, 10, 12);
    EXPECT_EQ(s1.getDurationHours(), 2);
    TimeSlot s2(2, 11, 13);
    sched.addTimeSlot(s1);
    EXPECT_THROW(sched.addTimeSlot(s2), ScheduleConflictException);
    sched.clearSchedule();

    MedicalSpecialist doc(5, "Dr. House", 45, "123", "LIC-1", "Trauma");
    HealthProfile hp(1, 1, 60.0);
    InjuryReport inj = doc.diagnoseInjury(1, hp, "Sprained ankle", true);
    inj.markRecovered();
    EXPECT_TRUE(doc.verifyDopingCompliance(true));

    FirstAidLog aid(1, 1, "Ice pack");
    aid.appendFollowUpNote("Rest 3 days");
    EXPECT_TRUE(aid.isCompleteRecord());

    Competition comp(1, "Minsk Cup", 8);
    EXPECT_FALSE(comp.isFull());
    DopingTest test(1, 1, true);
    EXPECT_THROW(comp.registerAthlete(member, hp, test), MedicalClearanceRequiredException);

    doc.grantMedicalClearance(hp);
EXPECT_THROW(comp.registerAthlete(member, hp, test), UnauthorizedAccessException);
test.certifyResult();
comp.registerAthlete(member, hp, test);
EXPECT_EQ(comp.getRemainingSlots(), 7);
EXPECT_THROW(BodyMeasurement(1, 1, -5.0, 1.80), SportsClubException);
BodyMeasurement bm(1, 1, 75.0, 1.80);
EXPECT_EQ(bm.classifyBMICategory(), "Normal");
BodyMeasurement bmLow(2, 1, 45.0, 1.80);
EXPECT_EQ(bmLow.classifyBMICategory(), "Underweight");
BodyMeasurement bmHigh(3, 1, 110.0, 1.80);
EXPECT_EQ(bmHigh.classifyBMICategory(), "Overweight");
TournamentBracket bracket(1, 1);
BoxingRing ring(3, "Main Ring", "6x6m", true);
MatchResult res(1, 1, 2, 3);
res.recordOnRing(ring);
bracket.addMatchResult(res);
EXPECT_EQ(bracket.getCompletedMatchesCount(), 1);
EXPECT_THROW(bracket.addMatchResult(res), CapacityExceededException);
bracket.resetBracket();
MembershipPlan mp(1, "Monthly", 30, 50.0);
Subscription sub(1, 1, mp);
AccessCard card(1, 1, "TOKEN-1");
AccessTurnstile gate(1, "Main");
gate.scanAndGrantEntry(card, sub);
card.blockCard();
EXPECT_THROW(gate.scanAndGrantEntry(card, sub), UnauthorizedAccessException);
EXPECT_THROW(FeedbackReview(1, 1, 9), SportsClubException);
FeedbackReview rev(1, 1, 5);
EXPECT_TRUE(rev.isPositiveFeedback());
ClubAnalytics analytics(1, 50);
analytics.recordReview(rev);
EXPECT_DOUBLE_EQ(analytics.computeAverageRating(), 5.0);
EXPECT_DOUBLE_EQ(analytics.computeRetentionRate(45), 90.0);
NotificationService notif(1, "Email");
notif.sendReminder(member, "Welcome to Olympia!");
EXPECT_EQ(notif.getSentMessagesCount(), 1);
}
