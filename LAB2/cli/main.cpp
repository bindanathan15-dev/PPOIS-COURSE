#include <algorithm>
#include <cctype>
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

int readIntInput() {
    int value = 0;
    while (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a valid number: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return value;
}

double readDoubleInput() {
    double value = 0.0;
    while (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid amount. Please enter a valid number: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return value;
}

std::string readTextLine(const std::string& prompt) {
    std::string text;
    std::cout << prompt;
    std::getline(std::cin, text);
    while (text.empty()) {
        std::cout << "Input cannot be empty. " << prompt;
        std::getline(std::cin, text);
    }
    return text;
}

bool isDigitChar(unsigned char ch) {
    return std::isdigit(ch) != 0;
}

bool isValidPhoneNumber(const std::string& phone) {
    if (phone.size() < 11) {
        return false;
    }
    if (phone.size() > 16) {
        return false;
    }
    if (phone.front() != '+') {
        return false;
    }
    return std::all_of(phone.begin() + 1, phone.end(), isDigitChar);
}

std::string readPhoneNumber() {
    std::string phone = readTextLine("Enter client phone (e.g. +375291234567): ");
    while (!isValidPhoneNumber(phone)) {
        std::cout << "[ERROR] Invalid phone format. Must start with '+' followed by 10 to 15 digits.\n";
        phone = readTextLine("Enter client phone (e.g. +375291234567): ");
    }
    return phone;
}

void printMainMenu(const std::string& activeMemberName, double walletBalance) {
    std::cout << "\n=============================================\n"
              << "   SPORTS CLUB MANAGEMENT SYSTEM (LAB 2)\n"
              << "   Active Client: " << activeMemberName << " ($" << walletBalance << ")\n"
              << "=============================================\n"
              << "1. Register New Client & Purchase Subscription\n"
              << "2. Check-In Client & Assign Locker\n"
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

    int nextMemberId = 1001;
    std::string currentClientName = "Dmitry Petrov";
    ClubMember member(nextMemberId, currentClientName, 24, "+375290001122", "Standard", 200.0);
    LoyaltyAccount loyalty(301, member.getId(), 50);
    MembershipPlan monthlyPlan(1, "Standard Monthly", 30, SportsClubConstants::BASE_MONTHLY_FEE);
    Subscription subscription(401, member.getId(), monthlyPlan);
    HealthProfile healthProfile(601, member.getId(), 64.0);bool running = true;
    while (running) {
        printMainMenu(currentClientName, member.getWalletBalance());
        int choice = readIntInput();
        try {
            if (choice == 1) {
                std::cout << "\n--- New Client Registration ---\n";
                std::string fullName = readTextLine("Enter client full name: ");
                std::cout << "Enter client age: ";
                int age = readIntInput();
                std::string phone = readPhoneNumber();
                std::cout << "Enter initial wallet deposit ($): ";
                double deposit = readDoubleInput();

                nextMemberId++;
                ClubMember newMember(nextMemberId, fullName, age, phone, "Standard", deposit);
                LoyaltyAccount newLoyalty(300 + nextMemberId, newMember.getId(), 0);
                Subscription newSub(400 + nextMemberId, newMember.getId(), monthlyPlan);
                HealthProfile newHealth(600 + nextMemberId, newMember.getId(), 65.0);

                Invoice invoice(700 + nextMemberId, newMember.getId(), monthlyPlan.getBasePrice(), SportsClubConstants::DEFAULT_TAX_RATE);
                Payment payment(800 + nextMemberId, 0.0, "Wallet");
                payment.executeWalletPayment(newMember, invoice);
                newSub.renew(monthlyPlan);
                club.registerMemberEnrollment();
                budget.depositRevenue(invoice.calculateTotalWithTax());

                member = newMember;
                loyalty = newLoyalty;
                subscription = newSub;
                healthProfile = newHealth;
                currentClientName = fullName;

                std::cout << "[OK] Client '" << currentClientName << "' (ID #" << member.getId()
                          << ") registered & subscription activated! Remaining balance: $"
                          << member.getWalletBalance() << "\n";
            } else if (choice == 2) {
                receptionist.checkInMember(member, &loyalty);
                receptionist.assignLockerToMember(lockerA1, member);
                AccessCard card(900 + member.getId(), member.getId(), "RFID-" + std::to_string(member.getId()));
                AccessTurnstile gate(1, "Main Entrance");
                gate.scanAndGrantEntry(card, subscription);
                std::cout << "[OK] " << currentClientName << " checked in! Locker #101 assigned. Loyalty points: "
                          << loyalty.getPointsBalance() << "\n";
            } else if (choice == 3) {
                crossfitClass.enrollMember(member);
                Booking booking(1100 + member.getId(), member.getId(), 501);
                receptionist.confirmMemberBooking(booking);
                std::string goalName = readTextLine("Enter workout plan focus (e.g. Hypertrophy, Cardio): ");
                WorkoutPlan plan = trainer.createCustomPlan(1200 + member.getId(), goalName);
                plan.addExercise(Exercise(1, "Barbell Squat", 4, 10));
                std::cout << "[OK] " << currentClientName << " enrolled in Group Class! Custom plan '"
                          << goalName << "' exercises: " << plan.getExerciseCount() << "\n";
            } else if (choice == 4) {
                doctor.grantMedicalClearance(healthProfile);
                DopingTest dopingTest(1300 + member.getId(), member.getId(), true);
                dopingTest.certifyResult();
                Competition tournament(1400 + member.getId(), "Minsk Open Boxing Cup", 16);
                tournament.registerAthlete(member, healthProfile, dopingTest);
                std::cout << "[OK] Medical clearance approved & " << currentClientName
                          << " registered for tournament!\n";
            } else if (choice == 5) {
                std::cout << "Enter client satisfaction rating (1-5): ";int rating = readIntInput();
                FeedbackReview review(1500 + member.getId(), member.getId(), rating);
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
