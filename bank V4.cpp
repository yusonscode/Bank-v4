#include <iostream>
#include <vector>
#include <format>
#include <limits>
#include <iterator>

struct bank_accounts {
    std::string names;
    int pin;
    double cash;
    std::vector<std::string> deposit_and_withdraw;
    std::vector<double> ammount_send_and_recieve;
    bool is_online = false;
};

void type_error_handling();
int pin_searcher(const std::vector<bank_accounts>& pin, int user_input);
double deposit(const double current_balance, double ammount);
double withdraw(const double current_balance, double ammount);
void show_history(const std::vector<std::string>& text, const std::vector<double>& ammount);

int main() {
    std::vector<bank_accounts> account = {
        {"Hinata", 1212, 350.49},
        {"Naruto", 2121, 500.00},
        {"Sasuke", 8787, 500.00},
        {"Sakura", 7878, 350.49}
    };

    int max_limit = 6;
    int attemps = max_limit;

    std::cout << "==============Welcome to Clima banks==============\n";
    while(true) {
        int pin_input = 0;

        std::cout << "Enter your pin: ";
        if(!(std::cin >> pin_input)) {
            type_error_handling();

            std::cout << "Type invalid, number only.\n";
            continue;
        }

        int arrays = pin_searcher(account, pin_input);

        if(arrays == -1) {
            attemps--;

            if(attemps > 0) {
                std::cout << std::format("Wrong pin! You have {} remaining", attemps);
                continue; 
            } else {
                std::cout << "Your account freeze";

                break;
            }
        }

        attemps = max_limit;
        
        std::cout << "\nHello! " << account[arrays].names << std::endl;
        account[arrays].is_online = true;

        do {
            int option_input = 0;
            double ammount_input = 0;

            std::cout << "Press 0 to exit \n";
            std::cout << "[1] Balance \n";
            std::cout << "[2] Deposit \n";
            std::cout << "[3] Withdraw \n";
            std::cout << "[4] History \n\n";

            std::cout << "Choose in the option above\n";
            if(!(std::cin >> option_input)) {
                type_error_handling();

                std::cout << "Type invalid, number only.\n";
                continue;
            }

            if(option_input == 0) {
                std::cout << "Thank you for using our services\n\n";
                account[arrays].is_online = false;

                std::cout << "==============Welcome to Clima banks==============\n";
                break;
            }

            switch(option_input) {
                case 1:
                std::cout << std::format("Your current balance is {}\n\n", account[arrays].cash);

                break;
                case 2:
                std::cout << "enter the ammount to deposit\n";
                std::cin >> ammount_input;
                
                {
                    double temp = deposit(account[arrays].cash, ammount_input);

                    if (temp > 0) {
                        account[arrays].cash = temp;
                        std::cout << std::format("Your current balance is {}\n\n", account[arrays].cash);

                        account[arrays].deposit_and_withdraw.push_back("deposit");
                        account[arrays].ammount_send_and_recieve.push_back(ammount_input);
                    }
                }

                break;
                case 3:
                std::cout << "Enter the ammount to withdraw\n";
                std::cin >> ammount_input;
                
                {
                    double temp = withdraw(account[arrays].cash, ammount_input);

                    if (temp > 0) {
                        account[arrays].cash = temp;
                        std::cout << std::format("Your current balance is {}\n\n", account[arrays].cash);

                        account[arrays].deposit_and_withdraw.push_back("withdraw");
                        account[arrays].ammount_send_and_recieve.push_back(ammount_input);
                    }
                }

                break;
                case 4:
                show_history(account[arrays].deposit_and_withdraw, account[arrays].ammount_send_and_recieve);
                break;
                default:
                    std::cout << "Invalid input, please try again.\n\n";
            }
        } while(true);
    }
}

void type_error_handling() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int pin_searcher(const std::vector<bank_accounts>& pin, int user_input) {
    for(int i = 0; i < std::ssize(pin); i++) {
        if(user_input == pin[i].pin) {
            return i;
        }
    }

    return -1;
}

double deposit(const double current_balance, double ammount) {
    if(ammount + current_balance > 500000 || ammount > 500000) {
        std::cout << "The ammount is exceeding limit\n\n";
        
        return 0;
    }

    if(ammount <= 0) {
        std::cout << "Invalid ammount\n\n";
        
        return 0;
    }

    return ammount + current_balance;
}

double withdraw(const double current_balance, double ammount) {
    if(ammount > current_balance) {
        std::cout << "Isuffient funds\n\n";

        return 0;
    }

    if(ammount <= 0) {
        std::cout << "Invalid ammount\n\n";

        return 0;
    }

    return current_balance - ammount;
}

void show_history(const std::vector<std::string>& text, const std::vector<double>& ammount) {
    if(text.empty()) {
        std::cout << "There's no record here\n\n";
    }

    for(int i = 0; i < std::ssize(text); i++) {
        std::cout << std::format("You successful to {} in the ammount of {}\n", text[i], ammount[i]);
    }
}