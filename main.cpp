#include <iostream>
#include <string>

// сделай пве режим со сложностью и начальным экраном (PvP / PvE), где в пве можно
// будет выбрать сложность с легкой - 2хгоблин/слизь, средней - 2хскелет/зомби, и сложной - 2хорк/голем
// При пве будет 3 монстра. У Игрока будет выбор: выбрать цель (1-3 без затраты хода), атаковать цель (25 урона и -ход), полечиться (+20 здоровья и -ход)
// Действие всего можно сделать 2 раза (два раза полечиться, ударить одного и другого или по очереди)
// После истечения ходов все выжившие монстры нанесут игроку свой урон, после чего игрок снова сможет походить
// У игрока и монстров постоянно видно количество здоровья (у игрока еще и кол-во ходов 2/2)
// При смерти монстра триггер сбросится (nullptr), а количество монстров уменьшится
// Конец игры произойдет, когда у игрока закончатся жизни, дибо когда все монстры проиграют

struct Player
{
    std::string name;
    int health = 100, energy = 50, potions = 3;
};

struct Monster
{
    std::string name;
    int health, damage;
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

void outputPlayerStats(const Player& player)
{
    std::cout << "\nХод Игрока " << player.name;
    std::cout << " (Здоровье: " << player.health << "/100)";
    std::cout << " (Энергия: " << player.energy << "/50)";
    std::cout << " (Зелья: " << player.potions << ")\n";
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
        outputPlayerStats(thisPlayer);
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

// поскорее бы уже заново пройти ту тему с разделением кода на разные файлы,
// чтобы это все не находилось в одном main'е...
void pveLogic()
{
    char difficulty;
    std::string input;
    short moves = 2, target = 0;
    
    while(true)
    {
        std::cout << "\nВыберите сложность:\n";
        std::cout << "1. Легкая\n";
        std::cout << "2. Средняя\n";
        std::cout << "3. Сложная\n\n> ";

        std::getline(std::cin, input);

        if(input.size() == 1)
        {
            if(input[0] == '1') difficulty = '1';
            else if(input[0] == '2') difficulty = '2';
            else if(input[0] == '3') difficulty = '3';
            else
            {
                std::cout << "Ошибка ввода!";
                continue;
            }
        }
        else
        {
            std::cout << "Ошибка ввода!";
            continue;
        }
        break;
    }

    Player player;

    // это костыль, тк я забыл, как объявлять все вместе, вроде slime("Slime",10,5)
    Monster slime; slime.name = "Slime"; slime.health = 10; slime.damage = 5;
    Monster goblin; goblin.name = "Goblin"; goblin.health = 20; goblin.damage = 10;

    // я тестировал только легкую сложность, так что я даже не уверен, можно ли пройти игру на любой другой сложности
    Monster skeleton; skeleton.name = "Skeleton"; skeleton.health = 20; skeleton.damage = 20;
    Monster zombie; zombie.name = "Zombie"; zombie.health = 35; zombie.damage = 15;

    Monster orc; orc.name = "Orc"; orc.health = 50; orc.damage = 15;
    Monster golem; golem.name = "Golem"; golem.health = 65; golem.damage = 20;

    Monster enemy1, enemy2, enemy3;

    // хотелось бы изучить случайные числа (раньше я знал функцию rand(), но, вроде бы, она
    // создает псевдослучайные числа и чтобы она выдавала случайные числа нужны были заморочки
    // со временем, так что я не стал над этим заморачиваться), чтобы не заранее определять
    // монстров, а случайно (как в РПГ, типа на легкой сложности могут попасться только слизни
    // с шансом в 70% и гоблины с шансом в 30%). Да и вообще, кроме игр, случайным числам можно
    // найти хорошее применение. Например в тестах, чтобы не писать 12, 4, -2, 0 итд, а эти числа
    // определялись случайно6 через какой-нибудь rand() % 100 (вроде это называется автотесты?)
    if(difficulty == '1') {enemy1 = slime; enemy2 = slime; enemy3 = goblin;}
    else if(difficulty == '2') {enemy1 = skeleton; enemy2 = skeleton; enemy3 = zombie;}
    else {enemy1 = orc; enemy2 = orc; enemy3 = golem;}

    while(true)
    {   
        if(moves == 0)
        {
            moves = 2;

            // позже введу обозначение таргета для наглядности
            if(enemy1.health > 0 || enemy2.health > 0 || enemy3.health > 0)
            {
                std::cout << "\nМонстры атакуют!\n\n";
                if(enemy1.health > 0)
                {
                    player.health -= enemy1.damage;
                    std::cout << enemy1.name << " наносит - " << enemy1.damage << " урона!\n";
                }
                if(enemy2.health > 0)
                {
                    player.health -= enemy2.damage;
                    std::cout << enemy2.name << " наносит - " << enemy2.damage << " урона!\n";
                }
                if(enemy3.health > 0)
                {
                    player.health -= enemy3.damage;
                    std::cout << enemy3.name << " наносит - " << enemy3.damage << " урона!\n";
                }

                if(player.health <= 0)
                {
                    std::cout << "\nВы проиграли!\n";
                    break;
                }
            }
        }
        else
        {
            int enemyCoutnt;
            
            while(true)
            {
                enemyCoutnt = 0;

                // потом вынесу это в отдельную функцию
                if(enemy1.health > 0)
                {
                    enemyCoutnt++;
                    std::cout << "\nМонстры:\n" << enemyCoutnt << ". - " << enemy1.name << " (" << enemy1.health << '/';
                    std::cout << (difficulty == '1' ? (enemy1.name == "Slime" ? slime.health : goblin.health) : (difficulty == '2' ? (enemy1.name == "Skeleton" ? skeleton.health : zombie.health) : (enemy1.name == "Orc" ? orc.health : golem.health))) << ")\n"; // просто ужасный костыль, зато рабочий. Тоже потом с ним разберусь
                }
                else
                {
                    if(enemy2.health > 0 || enemy3.health > 0)
                    {
                        std::swap(enemy1,enemy2); // при смерти монстра живые будут сдвигаться вверх по таблице
                        std::swap(enemy2,enemy3);
                        continue;
                        // таким способом получается одинаковые 2 и 3. Конечно, можно было бы приравнивать
                        // их к nullptr и переисать вообще все на тот случай, если значение будет ему равно,
                        // но этим можно заняться и позже, а пока я сделаю хотя-бы примитивную логику на этих костылях
                    }
                    else
                    {
                        std::cout << "\nПобеда!\n\n";
                    }
                }
                
                if(enemy2.health > 0)
                {
                    enemyCoutnt++;
                    std::cout << enemyCoutnt << ". - " << enemy2.name << " (" << enemy2.health << '/';
                    std::cout << (difficulty == '1' ? (enemy2.name == "Slime" ? slime.health : goblin.health) : (difficulty == '2' ? (enemy2.name == "Skeleton" ? skeleton.health : zombie.health) : (enemy2.name == "Orc" ? orc.health : golem.health))) << ")\n";
                }
                else
                {
                    if(enemy3.health > 0)
                    {
                        std::swap(enemy2,enemy3);
                        continue;
                    }
                }
                
                if(enemy3.health > 0)
                {
                    enemyCoutnt++;
                    std::cout << enemyCoutnt << ". - " << enemy3.name << " (" << enemy3.health << '/';
                    std::cout << (difficulty == '1' ? (enemy3.name == "Slime" ? slime.health : goblin.health) : (difficulty == '2' ? (enemy3.name == "Skeleton" ? skeleton.health : zombie.health) : (enemy3.name == "Orc" ? orc.health : golem.health))) << ")\n";
                }

                break;
            }

            if(enemyCoutnt == 0) break;

            std::cout << "\nВаши характеристики:\nЗдоровье: " << player.health;
            std::cout << "\nЭнергия: " << player.energy;
            std::cout << "\nЗелья лечения: " << player.potions << std::endl;

            std::cout << "\nВыберите действие: (" << moves << "/2)\n";
            std::cout << "1. Выбрать цель\n";
            std::cout << "2. Слабо атаковать цель\n";
            std::cout << "3. Сильно атаковать цель\n";
            std::cout << "4. Использовать зелье\n";
            std::cout << "5. Отдохнуть\n\n> ";

            // надо не забыть позже в v0.2.1 сделать отдельную функцию валидации ввода
            // типа inputValidation(1,5) - эта функция вернет true только если введется
            // число от 1 до 5 включительно, иначе false, а то мне уже надоело
            // выписывать десятки одинаковых строчек с проверкой ввода пользователя!!!
            std::getline(std::cin, input);

            if(input.size() == 1)
            {
                if(input[0] == '1')
                {
                    if(enemyCoutnt == 1)
                    {
                        target = 1;
                        moves--;
                    }
                    else
                    {
                        while(true)
                        {
                            std::cout << "\nВведите номер цели:\n\n> ";

                            std::getline(std::cin, input);

                            if(input.size() == 1)
                            {
                                if((input[0] == '1' || input[0] == '2') && enemyCoutnt == 2)
                                {
                                    target = (input[0] == '1' ? 1 : 2);
                                    moves--;
                                    break;
                                }
                                else if((input[0] >= '1' || input[0] <= '3') && enemyCoutnt == 3)
                                {
                                    target = (input[0] == '1' ? 1 : (input[0] == '2' ? 2 : 3));
                                    moves--;
                                    break;
                                }
                                else
                                {
                                    std::cout << "\nОшибка ввода!\n";
                                    continue;
                                }
                            }
                            else
                            {
                                std::cout << "\nОшибка ввода!\n";
                                continue;
                            }
                        }
                    }
                }
                else if(input[0] == '2')
                {
                    if(target == 0)
                    {
                        std::cout << "\nСначала выберите цель для атаки\n";
                        continue;
                    }
                    else
                    {
                        hit((target == 1 ? enemy1 : (target == 2 ? enemy2 : enemy3)).health,10,player.energy,0);
                        if((target == 1 ? enemy1 : (target == 2 ? enemy2 : enemy3)).health <= 0) target = 0;
                        moves--;
                    }
                }
                else if(input[0] == '3')
                {
                    if(target == 0)
                    {
                        std::cout << "\nСначала выберите цель для атаки\n";
                        continue;
                    }
                    else
                    {
                        if(!hit((target == 1 ? enemy1 : (target == 2 ? enemy2 : enemy3)).health,25,player.energy,20))
                        {
                            std::cout << "\nНедостаточно энергнии!\n";
                            continue;
                        }
                        if((target == 1 ? enemy1 : (target == 2 ? enemy2 : enemy3)).health <= 0) target = 0;
                        moves--;
                    }
                }
                else if(input[0] == '4')
                {
                    if(!heal(player.health, player.potions))
                    {
                        std::cout << "\nНедостаточно зелий!\n";
                        continue;
                    }
                    moves--;
                    continue;
                }
                else if(input[0] == '5')
                {
                    rest(player.energy);
                    moves--;
                    continue;
                }
                else
                {
                    std::cout << "\nОшибка ввода!\n";
                    continue;
                }
            }
            else
            {
                std::cout << "\nОшибка ввода!\n";
                continue;
            }
        }
    }
}

void pvpLogic()
{
    Player firstPlayer, secondPlayer;

    std::cout << "\nВведите имя 1 Игрока: ";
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

int main(){
    while(true)
    {
        std::string gameMode;
        std::cout << "Добро пожаловать в игру 'Последний Выживший'!\n";
        std::cout << "Выберите режим игры:\n\n";
        std::cout << "1 - Против монстров (PvE):\n";
        std::cout << "2 - Против другого игрока (PvP):\n\n> ";

        std::getline(std::cin,gameMode);

        if(gameMode.size() == 1)
        {
            if(gameMode[0] == '1')
            {
                pveLogic();
                break;
            }
            else if(gameMode[0] == '2')
            {
                pvpLogic();
                break;
            }
            else
            {
                std::cout << "Ошибка ввода!";
                continue;
            }
        }
        else
        {
            std::cout << "Ошибка ввода!";
            continue;
        }
        break;
    }
}