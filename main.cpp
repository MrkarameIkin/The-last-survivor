#include <iostream>
#include <string>

bool hit(int& playerHealth, int damage, int& playerEnergy, int energyConsumption)
{
    if(playerEnergy >= energyConsumption)
    {
        playerHealth -= damage;
        playerEnergy -= energyConsumption;
        return true;
    }
    else return false;
}

bool heal(int& playerHealth, int& potions)
{
    if(potions >= 1)
    {
        playerHealth += 30;
        potions--;
        if(playerHealth > 100) playerHealth = 100;
        return true;
    }
    else return false;
}

void rest(int& playerEnergy)
{
    playerEnergy += 15;
    if(playerEnergy > 50) playerEnergy = 50;
}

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

        std::getline(std::cin,choice);

        if(choice.size() == 1 && choice[0] >= '1' && choice[0] <= '4') return choice[0];
        else std::cout << "Неправильный ввод!\n";
    }
}

void turn(std::string& thisPlayer, int& thisPlayerHealth, int& anotherPlayerHealth, int& thisPlayerEnergy, int& thisPlayerPotions)
{
    char choice;

    while(true)
    {
        outputPlayerStats(thisPlayer,thisPlayerHealth,thisPlayerEnergy,thisPlayerPotions);
        choice = chooseAction();

        if(choice == '1')
        {
            hit(anotherPlayerHealth,10,thisPlayerEnergy,0);
            break;
        }
        else if(choice == '2')
        {
            if(hit(anotherPlayerHealth,25,thisPlayerEnergy,20))
            {
                break;
            }
            else std::cout << "Недостаточно энергии на удар!\n";
        }
        else if(choice == '3')
        {
            if(heal(thisPlayerHealth,thisPlayerPotions))
            {
                break;
            }
            else std::cout << "Не хватает зелий!\n";
        }
        else if(choice == '4')
        {
            rest(thisPlayerEnergy);
            break;
        }
        else std::cout << "Неправильный ввод!\n";
    }
}

int main(){
    std::string firstPlayer, secondPlayer;
    int firstPlayerHealth = 100, firstPlayerEnergy = 50, firstPlayerPotions = 3;
    int secondPlayerHealth = 100, secondPlayerEnergy = 50, secondPlayerPotions = 3;

    std::cout << "Введите имя 1 Игрока: ";
    std::getline(std::cin,firstPlayer);

    std::cout << "Введите имя 2 Игрока: ";
    std::getline(std::cin,secondPlayer);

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
        if(isFirstPlayerTurn) turn(firstPlayer, firstPlayerHealth, secondPlayerHealth, firstPlayerEnergy, firstPlayerPotions);
        else turn(secondPlayer, secondPlayerHealth, firstPlayerHealth, secondPlayerEnergy, secondPlayerPotions);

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