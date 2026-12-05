/**
 * @file SportsClubTests.cpp
 * @brief Comprehensive GoogleTest suite covering all 54 Sports Club classes and 13 custom exceptions.
 */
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
    member.topUpWallet(50.0);
    member.deductFromWallet(30.0);
    EXPECT_DOUBLE_EQ(member.getWalletBalance(), 120.0);
    member.upgradeMembershipLevel("VIP");
    EXPECT_EQ(member.getMembershipLevel(), "VIP");

    LoyaltyAccount loyalty(1, 1, 0);
    Receptionist rec(2, "Anna Kim", 24, "+375293333333", "Morning", 1);
    rec.checkInMember(member, &loyalty);
    EXPECT_EQ(member.getVisitsCount(), 1);
    EXPECT_EQ(loyalty.getPointsBalance(), SportsClubConstants::POINTS_PER_VISIT);

    PersonalTrainer pt(3, "Alex Coach", 30, "+375294444444", "Strength", 6, 40.0, 2);
    EXPECT_TRUE(pt.isSeniorCoach());
    pt.assignNewClient(member);
    WorkoutPlan plan = pt.createCustomPlan(10, "Strength");
    EXPECT_EQ(plan.getExerciseCount(), 0);
    pt.releaseClient();

    Manager mgr(4, "Boss", 40, "+375295555555", "Ops", 5000.0);
    ClubBudget budget(2026, 20000.0, 2000.0);
    EXPECT_TRUE(mgr.approveExpense(budget, 1000.0, "New weights"));
    EXPECT_FALSE(mgr.approveExpense(budget, 9000.0, "Too expensive"));
    EXPECT_GT(mgr.calculateStaffBonus(pt, 10), 0.0);
    mgr.registerSubordinate();
}

TEST(CorePeopleTest, ExceptionsAndSpecialists) {
    EXPECT_THROW(Person(1, "", 20, "123"), SportsClubException);
    ClubMember member(1, "Test User", 22, "123", "Basic", 10.0);
    EXPECT_THROW(member.deductFromWallet(50.0), InsufficientFundsException);

    PersonalTrainer pt(2, "Coach", 28, "123", "Cardio", 2, 20.0, 1);
    pt.assignNewClient(member);
    EXPECT_THROW(pt.assignNewClient(member), TrainerUnavailableException);

    Nutritionist nutri(3, "Dr. Food", 34, "123", "Board", 60.0);
    NutritionPlan diet = nutri.buildNutritionPlan(1, member, 1800);
    EXPECT_TRUE(diet.isWeightLossPlan());
    EXPECT_DOUBLE_EQ(nutri.calculateDailyProteinGrams(80.0, true), 160.0);

    Cleaner cleaner(4, "Clean Staff", 29, "123", "Hall A");
    TrainingZone zone(1, "Main Hall", 30);
    cleaner.sanitizeZone(zone);
    cleaner.reportEquipmentIssue(5, "Broken cable");
    EXPECT_THROW(cleaner.reportEquipmentIssue(-1, ""), SportsClubException);
}

TEST(FinanceSubscriptionsTest, PlansInvoicesPaymentsAndBudget) {
    MembershipPlan plan(1, "Annual Gold", 365, 100.0);
    EXPECT_TRUE(plan.isLongTermPlan());
    EXPECT_DOUBLE_EQ(plan.calculateAdjustedPrice(true), 150.0);

    DiscountPolicy policy(1, 30.0, true);
    EXPECT_DOUBLE_EQ(policy.applyPercentageDiscount(100.0, 20.0), 80.0);
    LoyaltyAccount loyalty(1, 1, 100);
    EXPECT_DOUBLE_EQ(policy.computeLoyaltyRebate(loyalty), 50.0);

    PromoCode promo("SAVE10", 10.0, 1);
    Invoice inv(1, 1, 100.0, 0.20);
    inv.applyPromo(promo);
    EXPECT_THROW(promo.redeem(), InvalidPromoCodeException);

    BankCard card("4111-XXXX", "Ivan Petrov", 500.0);
    CashRegister reg(1, 100.0);
    Payment pay(1, 0.0, "Card");
    pay.executeCardPayment(card, inv, reg);
    EXPECT_TRUE(inv.isPaid());
    pay.refundPayment(reg);
    EXPECT_THROW(pay.refundPayment(reg), SportsClubException);

    Subscription sub(1, 1, plan);
    EXPECT_TRUE(sub.isValidForEntry());
    sub.freeze(10);
    EXPECT_THROW(sub.isValidForEntry(), FrozenSubscriptionException);
    sub.unfreeze();
    sub.renew(plan);

    SalarySlip slip(1, 3, 1500.0, 200.0);
    slip.addBonus(100.0);
    EXPECT_DOUBLE_EQ(slip.calculateNetSalary(0.10), 1620.0);ClubBudget budget(2026, 5000.0, 1000.0);
    budget.depositRevenue(1000.0);
    EXPECT_THROW(budget.allocateExpense(5500.0), InsufficientFundsException);
}

TEST(FacilitiesEquipmentTest, ZonesLockersMachinesAndTickets) {
    SportsClub club(1, "Olympia", "Minsk");
    club.registerMemberEnrollment();
    EXPECT_GT(club.calculateUtilizationIndex(100), 0.0);
    club.removeMemberEnrollment();

    GymHall hall(1, "Iron Hall", 2, 4, 200.0);
    hall.setAirConditioning(true);
    EXPECT_DOUBLE_EQ(hall.calculateSpacePerMember(), 100.0);
    hall.admitPerson();
    hall.admitPerson();
    EXPECT_THROW(hall.admitPerson(), CapacityExceededException);
    hall.releasePerson();

    SwimmingPool pool(2, "Olympic Pool", 20, 8, 27.0);
    pool.adjustWaterTemperature(28.0);
    EXPECT_TRUE(pool.isWaterChemistrySafe());

    BoxingRing ring(3, "Pro Ring", "6x6m", true);
    EXPECT_TRUE(ring.canHostOfficialMatch());
    ring.recordRounds(5);

    Locker locker(10, true);
    locker.occupy(1);
    EXPECT_TRUE(locker.isOccupied());
    EXPECT_THROW(locker.occupy(2), LockerUnavailableException);
    locker.release();

    LockerRoom room(1, "Men", 60);
    EXPECT_TRUE(room.isLargeFacility());
    EXPECT_DOUBLE_EQ(room.calculateOccupancyRate(30), 50.0);

    CardioMachine treadmill(1, "RunPro", "Treadmill", 22);
    treadmill.recordCardioRun(5.0, 30);
    EXPECT_GT(treadmill.estimateCaloriesBurned(5.0), 0.0);
    treadmill.markOutOfOrder();
    EXPECT_THROW(treadmill.logUsage(1), EquipmentOutOfOrderException);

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
    WorkoutPlan plan(1, "Coach", "Power");
    plan.addExercise(ex);
    EXPECT_EQ(plan.calculatePlanTotalReps(), 40);

    GroupClass gc(1, "HIIT", 45, 1, "Advanced");
    EXPECT_GT(gc.estimateSessionCalories(), 0.0);
    gc.enrollMember(member);
    EXPECT_EQ(gc.getAvailableSpots(), 0);
    Booking booking(1, 1, 1);
    booking.confirm();
    booking.cancel(gc);
    EXPECT_FALSE(booking.isConfirmed());

    PersonalSession ps(2, "1-on-1 Boxing", 60, 1, trainer);
    ps.settleSessionPayment(member);
    ps.completeSession();
    EXPECT_TRUE(ps.isCompleted());

    Schedule sched(1, 2);
    TimeSlot s1(1, 10, 12);
    TimeSlot s2(2, 11, 13);
    sched.addTimeSlot(s1);
    EXPECT_THROW(sched.addTimeSlot(s2), ScheduleConflictException);

    MedicalSpecialist doc(5, "Dr. House", 45, "123", "LIC-1", "Trauma");
    HealthProfile hp(1, 1, 60.0);
    Competition comp(1, "Minsk Cup", 8);
    DopingTest test(1, 1, true);
    EXPECT_THROW(comp.registerAthlete(member, hp, test), MedicalClearanceRequiredException);

    doc.grantMedicalClearance(hp);
    test.certifyResult();
    comp.registerAthlete(member, hp, test);
    EXPECT_EQ(comp.getRemainingSlots(), 7);

    BodyMeasurement bm(1, 1, 75.0, 1.80);
    EXPECT_EQ(bm.classifyBMICategory(), "Normal");

    TournamentBracket bracket(1, 4);
    BoxingRing ring(3, "Main Ring", "6x6m", true);
    MatchResult res(1, 1, 2, 3);
    res.recordOnRing(ring);
    bracket.addMatchResult(res);
    EXPECT_EQ(bracket.getCompletedMatchesCount(), 1);

    MembershipPlan mp(1, "Monthly", 30, 50.0);
    Subscription sub(1, 1, mp);
    AccessCard card(1, 1, "TOKEN-1");
    AccessTurnstile gate(1, "Main");
    gate.scanAndGrantEntry(card, sub);
    card.blockCard();
    EXPECT_THROW(gate.scanAndGrantEntry(card, sub), UnauthorizedAccessException);FeedbackReview rev(1, 1, 5);
    EXPECT_TRUE(rev.isPositiveFeedback());
    ClubAnalytics analytics(1, 50);
    analytics.recordReview(rev);
    EXPECT_DOUBLE_EQ(analytics.computeAverageRating(), 5.0);
    EXPECT_DOUBLE_EQ(analytics.computeRetentionRate(45), 90.0);

    NotificationService notif(1, "Email");
    notif.sendReminder(member, "Welcome to Olympia!");
    EXPECT_EQ(notif.getSentMessagesCount(), 1);
}
