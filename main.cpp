#include <iostream>
#include <string>

void outputPlayerStats(std::string playerName, int playerHealth, int playerEnergy, int playerPotions)
{
    std::cout << "\nХод Игрока " << playerName;
    std::cout << " (Здоровье: " << playerHealth << "/100)";
    std::cout << " (Энергия: " << playerEnergy << "/50)";
    std::cout << " (Зелья: " << playerPotions << ")\n";
}

char chooseAction()
{
    std::string choice;

    while(true)
    {
        std::cout << "\n1. Обычная атака" << std::endl;
        std::cout << "2. Сильная атака" << std::endl;
        std::cout << "3. Выпить зелье" << std::endl;
        std::cout << "4. Отдохнуть" << std::endl;

        std::cin >> choice;

        if(choice == "1") return '1';
        else if(choice == "2") return '2';
        else if(choice == "3") return '3';
        else if(choice == "4") return '4';
        else std::cout << "Неправильный ввод!\n";
    }

    return 0; // на всякий случай
}

int main(){
    std::string firstPlayer, secondPlayer;
    int firstPlayerHealth = 100, firstPlayerEnergy = 50, firstPlayerPotions = 3;
    int secondPlayerHealth = 100, secondPlayerEnergy = 50, secondPlayerPotions = 3;
    char choice;

    std::cout << "Введите имя 1 Игрока: ";
    std::cin >> firstPlayer;

    std::cout << "Введите имя 2 Игрока: ";
    std::cin >> secondPlayer;

    std::cout << "\n========== АРЕНА ==========\n";

    std::cout << std::endl << firstPlayer << std::endl;
    std::cout << "Здоровье: " << firstPlayerHealth << std::endl;
    std::cout << "Энергия: " << firstPlayerEnergy << std::endl;
    std::cout << "Зелья: " << firstPlayerPotions << std::endl;

    std::cout << std::endl << secondPlayer << std::endl;
    std::cout << "Здоровье: " << secondPlayerHealth << std::endl;
    std::cout << "Энергия: " << secondPlayerEnergy << std::endl;
    std::cout << "Зелья: " << secondPlayerPotions << std::endl;

    std::cout << "\n===========================\n";
    std::cout << "Игра начинается!\n";

    for(bool isFirstPlayerTurn = true;;isFirstPlayerTurn = not isFirstPlayerTurn)
    {
        if(isFirstPlayerTurn)
        {
            while(true)
            {
                outputPlayerStats(firstPlayer,firstPlayerHealth,firstPlayerEnergy,firstPlayerPotions);
                choice = chooseAction();

                if(choice == '1')
                {
                    secondPlayerHealth -= 10;
                    break;
                }
                else if(choice == '2')
                {
                    if(firstPlayerEnergy >= 20)
                    {
                        firstPlayerEnergy -= 20;
                        secondPlayerHealth -= 25;
                        break;
                    }
                    else std::cout << "Недостаточно энергии на удар!\n";
                }
                else if(choice == '3')
                {
                    if(firstPlayerPotions >= 1)
                    {
                        firstPlayerPotions -= 1;
                        firstPlayerHealth += 30;
                        if(firstPlayerHealth > 100) firstPlayerHealth = 100;
                        break;
                    }
                    else std::cout << "Не хватает зелий!\n";
                }
                else if(choice == '4')
                {
                    firstPlayerEnergy += 15;
                    if(firstPlayerEnergy > 50) firstPlayerEnergy = 50;
                    break;
                }
                else std::cout << "Неправильный ввод!\n";
            }
        }
        else
        {
            while(true)
            {
                outputPlayerStats(secondPlayer,secondPlayerHealth,secondPlayerEnergy,secondPlayerPotions);
                choice = chooseAction();
                
                if(choice == '1')
                {
                    firstPlayerHealth -= 10;
                    break;
                }
                else if(choice == '2')
                {
                    if(secondPlayerEnergy >= 20)
                    {
                        secondPlayerEnergy -= 20;
                        firstPlayerHealth -= 25;
                        break;
                    }
                    else std::cout << "Недостаточно энергии на удар!\n";
                }
                else if(choice == '3')
                {
                    if(secondPlayerPotions >= 1)
                    {
                        secondPlayerPotions -= 1;
                        secondPlayerHealth += 30;
                        if(secondPlayerHealth > 100) secondPlayerHealth = 100;
                        break;
                    }
                    else std::cout << "Не хватает зелий!\n";
                }
                else if(choice == '4')
                {
                    secondPlayerEnergy += 15;
                    if(secondPlayerEnergy > 50) secondPlayerEnergy = 50;
                    break;
                }
                else std::cout << "Неправильный ввод!\n";
            }
        }

        if(firstPlayerHealth <= 0)
        {
            std::cout << "\nИгрок " << secondPlayer << " Побеждает!\n";
            break;
        }
        else if(secondPlayerHealth <= 0)
        {
            std::cout << "\nИгрок " << firstPlayer << " Побеждает!\n";
            break;
        }
    }
}