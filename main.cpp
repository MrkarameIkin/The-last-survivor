#include <iostream>
#include <string>

int main(){
    std::string fPlayer, sPlayer;
    int fHealth = 100, fEnergy = 50, fPoisons = 3;
    int sHealth = 100, sEnergy = 50, sPoisons = 3;
    char choice;

    std::cout << "Введите имя 1 Игрока: ";
    std::cin >> fPlayer;

    std::cout << "Введите имя 2 Игрока: ";
    std::cin >> sPlayer;

    std::cout << "\n========== АРЕНА ==========\n";

    std::cout << std::endl << fPlayer << std::endl;
    std::cout << "Здоровье: " << fHealth << std::endl;
    std::cout << "Энергия: " << fEnergy << std::endl;
    std::cout << "Зелья: " << fPoisons << std::endl;

    std::cout << std::endl << sPlayer << std::endl;
    std::cout << "Здоровье: " << sHealth << std::endl;
    std::cout << "Энергия: " << sEnergy << std::endl;
    std::cout << "Зелья: " << sPoisons << std::endl;

    std::cout << "\n===========================\n";
    std::cout << "Игра начинается!\n";

    for(bool flag = false;;flag = not flag)
    {
        if(flag)
        {
            std::cout << "\nХод Игрока " << fPlayer;
            std::cout << " (Здоровье: " << fHealth << "/100)";
            std::cout << " (Энергия: " << fEnergy << "/50)";
            std::cout << " (Зелья: " << fPoisons << ")\n";

            std::cout << "\n1. Обычная атака" << std::endl;
            std::cout << "2. Сильная атака" << std::endl;
            std::cout << "3. Выпить зелье" << std::endl;
            std::cout << "4. Отдохнуть" << std::endl;

            for(;;)
            {
                std::cin >> choice;

                if(choice == '1')
                {
                    sHealth-=10;
                    break;
                }
                else if(choice == '2')
                {
                    if(fEnergy>=20)
                    {
                        fEnergy-=20;
                        sHealth-=25;
                        break;
                    }
                    else std::cout << "Недостаточно энергии на удар!\n";
                }
                else if(choice == '3')
                {
                    if(fPoisons>=1)
                    {
                        fPoisons-=1;
                        fHealth+=30;
                        if(fHealth > 100) fHealth = 100;
                        break;
                    }
                    else std::cout << "Не хватает зелий!\n";
                }
                else if(choice == '4')
                {
                    fEnergy+=15;
                    if(fEnergy > 50) fEnergy = 50;
                    break;
                }
                else std::cout << "Неправильный ввод!\n";
            }
        }
        else
        {
            std::cout << "\nХод Игрока " << sPlayer;
            std::cout << " (Здоровье: " << sHealth << "/100)";
            std::cout << " (Энергия: " << sEnergy << "/50)";
            std::cout << " (Зелья: " << sPoisons << ")\n";

            std::cout << "\n1. Обычная атака" << std::endl;
            std::cout << "2. Сильная атака" << std::endl;
            std::cout << "3. Выпить зелье" << std::endl;
            std::cout << "4. Отдохнуть" << std::endl;

            for(;;)
            {
                std::cin >> choice;

                if(choice == '1')
                {
                    fHealth-=10;
                    break;
                }
                else if(choice == '2')
                {
                    if(sEnergy>=20)
                    {
                        sEnergy-=20;
                        fHealth-=25;
                        break;
                    }
                    else std::cout << "Недостаточно энергии на удар!\n";
                }
                else if(choice == '3')
                {
                    if(sPoisons>=1)
                    {
                        sPoisons-=1;
                        sHealth+=30;
                        if(fHealth > 100) sHealth = 100;
                        break;
                    }
                    else std::cout << "Не хватает зелий!\n";
                }
                else if(choice == '4')
                {
                    sEnergy+=15;
                    if(sEnergy > 50) sEnergy = 50;
                    break;
                }
                else std::cout << "Неправильный ввод!\n";
            }
        }

        if(fHealth <= 0)
        {
            std::cout << "\nИгрок " << fPlayer << " Побеждает!\n";
            break;
        }
        else if(sHealth <= 0)
        {
            std::cout << "\nИгрок " << sPlayer << " Побеждает!\n";
            break;
        }
    }
}