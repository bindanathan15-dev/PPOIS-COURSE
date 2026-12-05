/**
 * @file main.cpp
 * @brief Interactive Console Interface (CLI) demonstrating the Sports Club domain model.
 */
#include <iostream>
#include <limits>
#include <string>
#include "core/Constants.h"
#include "core/CorePeople.h"
#include "exceptions/SportsClubException.h"
#include "facilities/FacilitiesEquipment.h"
#include "finance/FinanceSubscriptions.h"
#include "health/HealthCompetitions.h"
#include "services/ServicesAnalytics.h"
#include "training/TrainingSchedule.h"

/**
 * @brief Safely reads an integer menu choice from standard input.
 * @return Valid integer entered by the user.
 */
int readMenuChoice() {
    int choice = 0;
    while (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a number: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return choice;
}

/**
 * @brief Displays the interactive console menu options.
 */
void printMainMenu() {
    std::cout << "\n=============================================\n"
              << "   SPORTS CLUB MANAGEMENT SYSTEM (LAB 2)\n"
              << "=============================================\n"
              << "1. Register Member & Purchase Subscription\n"
              << "2. Check-In Member & Assign Locker\n"
              << "3. Book Group Class & Personal Workout\n"
              << "4. Medical Examination & Tournament Entry\n"
              << "5. Generate Club Analytics & Budget Report\n"
              << "0. Exit\n"
              << "Select an option: ";
}

int main() {
    SportsClub club(1, "Olympia Elite Sports Club", "100 Victory Ave, Minsk");
    ClubBudget budget(2026, 25000.0, 5000.0);
    CashRegister cashRegister(1, 500.0);
    ClubAnalytics analytics(1, 100);
    Receptionist receptionist(10, "Elena Ivanova", 26, "+375291112233", "Morning", 1);
    PersonalTrainer trainer(20, "Alexei Sokolov", 32, "+375294445566", "Strength", 7, 30.0, 10);
    MedicalSpecialist doctor(30, "Dr. Victor Morozov", 45, "+375297778899", "MED-901", "Sports Medicine");
    Locker lockerA1(101, true);
    GroupClass crossfitClass(501, "Morning CrossFit", 60, 15, "Intermediate");

    ClubMember member(1001, "Dmitry Petrov", 24, "+375290001122", "Standard", 200.0);
    LoyaltyAccount loyalty(301, member.getId(), 50);
    MembershipPlan monthlyPlan(1, "Standard Monthly", 30, SportsClubConstants::BASE_MONTHLY_FEE);
    Subscription subscription(401, member.getId(), monthlyPlan);
    HealthProfile healthProfile(601, member.getId(), 64.0);

    bool running = true;
    while (running) {
        printMainMenu();
        int choice = readMenuChoice();
        try {
            if (choice == 1) {
                Invoice invoice(701, member.getId(), monthlyPlan.getBasePrice(), SportsClubConstants::DEFAULT_TAX_RATE);
                Payment payment(801, 0.0, "Wallet");
                payment.executeWalletPayment(member, invoice);
                subscription.renew(monthlyPlan);
                club.registerMemberEnrollment();
                budget.depositRevenue(invoice.calculateTotalWithTax());
                std::cout << "[OK] Subscription renewed! Remaining wallet balance: $" << member.getWalletBalance() << "\n";
            } else if (choice == 2) {
                receptionist.checkInMember(member, &loyalty);
                receptionist.assignLockerToMember(lockerA1, member);
                AccessCard card(901, member.getId(), "RFID-1001");
                AccessTurnstile gate(1, "Main Entrance");
                gate.scanAndGrantEntry(card, subscription);
                std::cout << "[OK] Member checked in! Locker #101 assigned. Loyalty points: " << loyalty.getPointsBalance() << "\n";
            } else if (choice == 3) {crossfitClass.enrollMember(member);
                Booking booking(1101, member.getId(), 501);
                receptionist.confirmMemberBooking(booking);
                WorkoutPlan plan = trainer.createCustomPlan(1201, "Hypertrophy & Core");
                plan.addExercise(Exercise(1, "Barbell Squat", 4, 10));
                std::cout << "[OK] Enrolled in Group Class! Custom plan exercises: " << plan.getExerciseCount() << "\n";
            } else if (choice == 4) {
                doctor.grantMedicalClearance(healthProfile);
                DopingTest dopingTest(1301, member.getId(), true);
                dopingTest.certifyResult();
                Competition tournament(1401, "Minsk Open Boxing Cup", 16);
                tournament.registerAthlete(member, healthProfile, dopingTest);
                std::cout << "[OK] Medical clearance approved & athlete registered for tournament!\n";
            } else if (choice == 5) {
                FeedbackReview review(1501, member.getId(), 5);
                analytics.recordReview(review);
                std::cout << "[REPORT] Club: " << club.getClubName()
                          << " | Average Rating: " << analytics.computeAverageRating() << "/5"
                          << " | Net Budget: $" << budget.calculateNetBalance() << "\n";
            } else if (choice == 0) {
                running = false;
                std::cout << "Exiting Sports Club System. Goodbye!\n";
            } else {
                std::cout << "Unknown option. Please select 0-5.\n";
            }
        } catch (const SportsClubException& ex) {
            std::cout << "[DOMAIN ERROR] " << ex.what() << "\n";
        }
    }
    return 0;
}
