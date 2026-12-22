#include <iostream>
#include <string>

int main(){
    std::string firstPlayer, secondPlayer;
    int fHealth = 100, firstPlayerEnergy = 50, firstPlayerPotions = 3;
    int sHealth = 100, secondPlayerEnergy = 50, secondPlayerPotions = 3;
    char choice;

    std::cout << "Введите имя 1 Игрока: ";
    std::cin >> firstPlayer;

    std::cout << "Введите имя 2 Игрока: ";
    std::cin >> secondPlayer;

    std::cout << "\n========== АРЕНА ==========\n";

    std::cout << std::endl << firstPlayer << std::endl;
    std::cout << "Здоровье: " << fHealth << std::endl;
    std::cout << "Энергия: " << firstPlayerEnergy << std::endl;
    std::cout << "Зелья: " << firstPlayerPotions << std::endl;

    std::cout << std::endl << secondPlayer << std::endl;
    std::cout << "Здоровье: " << sHealth << std::endl;
    std::cout << "Энергия: " << secondPlayerEnergy << std::endl;
    std::cout << "Зелья: " << secondPlayerPotions << std::endl;

    std::cout << "\n===========================\n";
    std::cout << "Игра начинается!\n";

    for(bool isFirstPlayerTurn = true;;isFirstPlayerTurn = not isFirstPlayerTurn)
    {
        if(isFirstPlayerTurn)
        {
            std::cout << "\nХод Игрока " << firstPlayer;
            std::cout << " (Здоровье: " << fHealth << "/100)";
            std::cout << " (Энергия: " << firstPlayerEnergy << "/50)";
            std::cout << " (Зелья: " << firstPlayerPotions << ")\n";

            std::cout << "\n1. Обычная атака" << std::endl;
            std::cout << "2. Сильная атака" << std::endl;
            std::cout << "3. Выпить зелье" << std::endl;
            std::cout << "4. Отдохнуть" << std::endl;

            while(true)
            {
                std::cin >> choice;

                if(choice == '1')
                {
                    sHealth -= 10;
                    break;
                }
                else if(choice == '2')
                {
                    if(firstPlayerEnergy >= 20)
                    {
                        firstPlayerEnergy -= 20;
                        sHealth -= 25;
                        break;
                    }
                    else std::cout << "Недостаточно энергии на удар!\n";
                }
                else if(choice == '3')
                {
                    if(firstPlayerPotions >= 1)
                    {
                        firstPlayerPotions -= 1;
                        fHealth += 30;
                        if(fHealth > 100) fHealth = 100;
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
            std::cout << "\nХод Игрока " << secondPlayer;
            std::cout << " (Здоровье: " << sHealth << "/100)";
            std::cout << " (Энергия: " << secondPlayerEnergy << "/50)";
            std::cout << " (Зелья: " << secondPlayerPotions << ")\n";

            std::cout << "\n1. Обычная атака" << std::endl;
            std::cout << "2. Сильная атака" << std::endl;
            std::cout << "3. Выпить зелье" << std::endl;
            std::cout << "4. Отдохнуть" << std::endl;

            for(;;)
            {
                std::cin >> choice;

                if(choice == '1')
                {
                    fHealth -= 10;
                    break;
                }
                else if(choice == '2')
                {
                    if(secondPlayerEnergy >= 20)
                    {
                        secondPlayerEnergy -= 20;
                        fHealth -= 25;
                        break;
                    }
                    else std::cout << "Недостаточно энергии на удар!\n";
                }
                else if(choice == '3')
                {
                    if(secondPlayerPotions >= 1)
                    {
                        secondPlayerPotions -= 1;
                        sHealth += 30;
                        if(sHealth > 100) sHealth = 100;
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
        if(fHealth <= 0)
        {
            std::cout << "\nИгрок " << secondPlayer << " Побеждает!\n";
            break;
        }
        else if(sHealth <= 0)
        {
            std::cout << "\nИгрок " << firstPlayer << " Побеждает!\n";
            break;
        }
    }
}