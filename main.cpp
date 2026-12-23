#include <iostream>
#include <string>

struct Player
{
    std::string name;
    int health = 100, energy = 50, potions = 3;
};

bool hit(int& playerHealth, int damage, int& playerEnergy, int energyConsumption)
{
    if(playerEnergy < energyConsumption) return false;
    else
    {
        playerHealth -= damage;
        playerEnergy -= energyConsumption;
        return true;
    }
}

bool heal(int& playerHealth, int& potions)
{
    if(potions <= 0) return false;
    else
    {
        playerHealth += 30;
        potions--;
        if(playerHealth > 100) playerHealth = 100;
        return true;
    }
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

void turn(Player& thisPlayer, Player& anotherPlayer)
{
    char choice;

    while(true)
    {
        outputPlayerStats(thisPlayer.name,thisPlayer.health,thisPlayer.energy,thisPlayer.potions);
        choice = chooseAction();

        if(choice == '1')
        {
            hit(anotherPlayer.health,10,thisPlayer.energy,0);
            break;
        }
        else if(choice == '2')
        {
            if(hit(anotherPlayer.health,25,thisPlayer.energy,20)) break;
            else std::cout << "Недостаточно энергии на удар!\n";
        }
        else if(choice == '3')
        {
            if(heal(thisPlayer.health,thisPlayer.potions)) break;
            else std::cout << "Не хватает зелий!\n";
        }
        else if(choice == '4')
        {
            rest(thisPlayer.energy);
            break;
        }
        else std::cout << "Неправильный ввод!\n";
    }
}

int main(){
    Player firstPlayer, secondPlayer;

    std::cout << "Введите имя 1 Игрока: ";
    std::getline(std::cin,firstPlayer.name);

    std::cout << "Введите имя 2 Игрока: ";
    std::getline(std::cin,secondPlayer.name);

    std::cout << "\n========== АРЕНА ==========\n";

    std::cout << std::endl << firstPlayer.name << std::endl;
    std::cout << "Здоровье: " << firstPlayer.health << std::endl;
    std::cout << "Энергия: " << firstPlayer.energy << std::endl;
    std::cout << "Зелья: " << firstPlayer.potions << std::endl;

    std::cout << std::endl << secondPlayer.name << std::endl;
    std::cout << "Здоровье: " << secondPlayer.health << std::endl;
    std::cout << "Энергия: " << secondPlayer.energy << std::endl;
    std::cout << "Зелья: " << secondPlayer.potions << std::endl;

    std::cout << "\n===========================\n";
    std::cout << "Игра начинается!\n";

    for(bool isFirstPlayerTurn = true;;isFirstPlayerTurn = not isFirstPlayerTurn)
    {
        if(isFirstPlayerTurn) turn(firstPlayer, secondPlayer);
        else turn(secondPlayer, firstPlayer);

        if(firstPlayer.health <= 0)
        {
            std::cout << "\nИгрок " << secondPlayer.name << " Побеждает!\n";
            break;
        }
        else if(secondPlayer.health <= 0)
        {
            std::cout << "\nИгрок " << firstPlayer.name << " Побеждает!\n";
            break;
        }
    }
}