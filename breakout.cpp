#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
#include <windows.h>
#include "help.h"
using namespace std;

void Game(int& lives, int& score, int difficulty);
void loadSavedGame();
void drawBox(int box_x, int box_y);
void removeBox(int box_x, int box_y);
void removeBrick(int x1_brick, int y1_brick, int x2_brick, int y2_brick);
void removeEllipse(int x1, int y1, int x2, int y2);
void drawEllipse(int x1, int y1, int x2, int y2);
void printMenu(int difficulty);
int count(int array[][5]);
void saveGameState(int x1_ball, int y1_ball, int x2_ball, int y2_ball, int paddle_x, int paddle_y, int array[][5], int ballSpeedX, int ballSpeedY, int score, int lives, int difficulty);

int difficultyMenuChoice = 1;

void drawBox(int box_x, int box_y) {
    myRect(box_x, box_y, box_x + 100, box_y + 20, 0, 0, 255, 255, 255, 0);
}

void removeBox(int box_x, int box_y) {
    myRect(box_x, box_y, box_x + 100, box_y + 20, 0, 0, 0);
}

void removeBrick(int x1_brick, int y1_brick, int x2_brick, int y2_brick) {
    myRect(x1_brick, y1_brick, x2_brick, y2_brick, 0, 0, 0);
}

void removeEllipse(int x1, int y1, int x2, int y2) {
    myEllipse(x1, y1, x2, y2, 0, 0, 0, 0, 0, 0);
}

void drawEllipse(int x1, int y1, int x2, int y2) {
    myEllipse(x1, y1, x2, y2, 200, 200, 200, 100, 0, 200);
}

void printMenu(int difficulty) {
    drawText(20, 450, 150, 128, 0, 128, "PLAY");
    drawText(20, 370, 200, 0, 128, 128, "HIGHEST SCORES");
    drawText(20, 400, 250, 128, 128, 0, "DIFFICULTY");
    drawText(20, 400, 300, 100, 0, 100, "SAVED GAME");

    int key = 0;
    int number = 0;
    int choice;

    while (true) {
        if (isKeyPressed(key)) {
            int lives = 3;
            int score = 0;

            // 4 means down and 2 means up
            if (key == 5 && number == 1) {
                system("cls");
                Game(lives, score, difficulty);
                break;
            }
            else if (key == 5 && number == 2) {
                system("cls");

                char name[100];
                char highest_score[100];

                ifstream inFile("scores.txt");
                if (inFile.is_open()) {
                    int y = 200;
                    while (inFile >> name >> highest_score) {
                        drawText(20, 350, y, 255, 0, 0, name);        // Name column
                        drawText(20, 550, y, 255, 0, 255, highest_score); // Score column
                        y += 50;
                    }
                    inFile.close();
                }

                int helmKey = 0;
                while (true) {
                    if (isKeyPressed(helmKey)) {
                        if (helmKey == 7) {
                            system("cls");
                            printMenu(difficulty);
                        }
                    }
                }
            }
            else if (key == 5 && number == 3) {
                int key = 0;
                system("cls");

                while (true) {
                    // Highlight based on selection
                    if (difficultyMenuChoice == 1) {
                        drawText(20, 400, 200, 255, 0, 0, "EASY");  // Highlighted
                        drawText(20, 400, 300, 200, 100, 0, "HARD"); // Normal
                    }
                    else {
                        drawText(20, 400, 200, 200, 100, 0, "EASY");  // Normal
                        drawText(20, 400, 300, 255, 0, 0, "HARD");    // Highlighted
                    }

                    if (isKeyPressed(key)) {
                        if ((key == 2 || key == 4)) { // Up or Down key
                            
                            difficultyMenuChoice = (difficultyMenuChoice == 1) ? 2 : 1; // Toggle selection
                        }
                        else if (key == 7) {
                           
                            system("cls");
                            printMenu(difficulty);
                        }
                        else if (key == 5) { // Assume 5 is "Enter"
                            if (difficultyMenuChoice == 1) {
                                system("cls");
                                printMenu(difficultyMenuChoice);
                            }
                            else {
                                system("cls");
                                printMenu(difficultyMenuChoice);
                            }
                        }
                    }
                    Sleep(100); // Prevent rapid key toggling
                }
            }
            else if (key == 5 && number == 4) {
                
                loadSavedGame();
            }

            if (key == 4 && number == 0) {
                
                drawText(20, 450, 150, 255, 0, 0, "PLAY");
                drawText(20, 370, 200, 0, 128, 128, "HIGHEST SCORES");
                drawText(20, 400, 250, 128, 128, 0, "DIFFICULTY");
                drawText(20, 400, 300, 100, 0, 100, "SAVED GAME");
                number = 1;
            }
            else if (key == 4 && number == 1) {
                
                drawText(20, 370, 200, 0, 255, 0, "HIGHEST SCORES");
                drawText(20, 400, 250, 128, 128, 0, "DIFFICULTY");
                drawText(20, 450, 150, 128, 0, 128, "PLAY");
                drawText(20, 400, 300, 100, 0, 100, "SAVED GAME");
                number = 2;
            }
            else if (key == 2 && number == 1) {
            
                drawText(20, 400, 300, 255, 0, 255, "SAVED GAME");
                drawText(20, 370, 200, 0, 128, 128, "HIGHEST SCORES");
                drawText(20, 400, 250, 128, 128, 0, "DIFFICULTY");
                drawText(20, 450, 150, 128, 0, 128, "PLAY");
                number = 4;
            }
            else if (key == 4 && number == 2) {
                
                drawText(20, 400, 250, 255, 255, 255, "DIFFICULTY");
                drawText(20, 450, 150, 128, 0, 128, "PLAY");
                drawText(20, 370, 200, 0, 128, 128, "HIGHEST SCORES");
                drawText(20, 400, 300, 100, 0, 100, "SAVED GAME");
                number = 3;
            }
            else if (key == 2 && number == 2) {
               
                drawText(20, 450, 150, 255, 0, 0, "PLAY");
                drawText(20, 370, 200, 0, 128, 128, "HIGHEST SCORES");
                drawText(20, 400, 250, 128, 128, 0, "DIFFICULTY");
                drawText(20, 400, 300, 100, 0, 100, "SAVED GAME");
                number = 1;
            }
            else if (key == 4 && number == 3) {
                
                drawText(20, 400, 300, 255, 0, 255, "SAVED GAME");
                drawText(20, 450, 150, 128, 0, 128, "PLAY");
                drawText(20, 370, 200, 0, 128, 128, "HIGHEST SCORES");
                drawText(20, 400, 250, 128, 128, 0, "DIFFICULTY");
                number = 4;
            }
            else if (key == 2 && number == 3) {
                
                drawText(20, 370, 200, 0, 255, 0, "HIGHEST SCORES");
                drawText(20, 450, 150, 128, 0, 128, "PLAY");
                drawText(20, 400, 250, 128, 128, 0, "DIFFICULTY");
                drawText(20, 400, 300, 100, 0, 100, "SAVED GAME");
                number = 2;
            }
            else if (key == 4 && number == 4) {
                
                drawText(20, 450, 150, 255, 0, 0, "PLAY");
                drawText(20, 400, 300, 100, 0, 100, "SAVED GAME");
                drawText(20, 370, 200, 0, 128, 128, "HIGHEST SCORES");
                drawText(20, 400, 250, 128, 128, 0, "DIFFICULTY");
                number = 1;
            }
            else if (key == 2 && number == 4) {
                
                drawText(20, 400, 250, 255, 255, 255, "DIFFICULTY");
                drawText(20, 450, 150, 128, 0, 128, "PLAY");
                drawText(20, 370, 200, 0, 128, 128, "HIGHEST SCORES");
                drawText(20, 400, 300, 100, 0, 100, "SAVED GAME");
                number = 3;
            }
        }
    }
}
int count(int array[][5]) {
    int count = 0;
    int i = 0;
    while (i < 90) {
        if (array[i][4] == 1) {
            count++;
        }
        i++;
    }
    return count;
}

void saveGameState(int x1_ball, int y1_ball, int x2_ball, int y2_ball, int paddle_x, int paddle_y, int array[][5], int ballSpeedX, int ballSpeedY, int score, int lives, int difficulty) {
    ofstream inFile;
    inFile.open("credentials.txt");

    inFile << x1_ball << endl
        << y1_ball << endl
        << x2_ball << endl
        << y2_ball << endl
        << paddle_x << endl
        << paddle_y << endl
        << ballSpeedX << endl
        << ballSpeedY << endl
        << score << endl
        << lives << endl
        << difficulty << endl;

    for (int i = 0; i < 90; i++) {
        inFile << array[i][0] << endl
            << array[i][1] << endl
            << array[i][2] << endl
            << array[i][3] << endl
            << array[i][4] << endl;
    }

    inFile.close();
}

void loadSavedGame() {
    int x1_ball_c, y1_ball_c, x2_ball_c, y2_ball_c, paddle_x_c, paddle_y_c, array_c[90][5], ballSpeedX_c, ballSpeedY_c, score_c, lives_c, difficulty_c, bricksDestroyed = 0;
    ifstream outFile;
    outFile.open("credentials.txt");

    outFile >> x1_ball_c >> y1_ball_c >> x2_ball_c >> y2_ball_c >> paddle_x_c >> paddle_y_c >> ballSpeedX_c >> ballSpeedY_c >> score_c >> lives_c >> difficulty_c;

    for (int j = 0; j < 90; j++) {
        outFile >> array_c[j][0] >> array_c[j][1] >> array_c[j][2] >> array_c[j][3] >> array_c[j][4];
    }

    system("cls");

    int whichKey = 0;
    srand(static_cast<unsigned int>(time(0)));
    int left_limit = 20, right_limit = 828, top_limit = 60, bottom_limit = 360;
    int step_size = 12;
    char direction = ' ';
    string tempScore;
    string tempString = to_string(lives_c);
    char charArray[100];
    strcpy_s(charArray, tempString.c_str());

    system("cls");

    drawText(20, 30, 400, 255, 128, 0, "Lives: ");
    drawText(20, 150, 400, 255, 128, 0, charArray);
    drawText(20, 10, 10, 0, 255, 0, "Breakout Game");
    drawText(20, 30, 500, 255, 0, 128, "Score: ");
    drawText(20, 150, 500, 255, 0, 0, "0");

    myRect(left_limit - 2, top_limit - 2, right_limit + 2, bottom_limit + 2, 255, 0, 0);
    drawBox(paddle_x_c, paddle_y_c);
    myEllipse(x1_ball_c, y1_ball_c, x2_ball_c, y2_ball_c, 200, 200, 100, 0, 200, 0);

    for (int k = 0; k < 90; k++) {
        if (array_c[k][4] == 1) {
            myRect(array_c[k][0], array_c[k][1], array_c[k][2], array_c[k][3], 0, 0, 70, 250, 100, 0);
        }
    }

    Sleep(1000);

    while (whichKey != 7) {
        if (isKeyPressed(whichKey)) {
            switch (whichKey) {
            case 1: direction = 'L'; break;
            case 2: direction = 'U'; break;
            case 3: direction = 'R'; break;
            case 4: direction = 'D'; break;
            }
        }

        if (whichKey == 8) { // Assuming 8 is 'P'
            system("cls");
            int pauseMenuChoice = 1;
            int key = 0;

            while (true) {
                if (pauseMenuChoice == 1) {
                    drawText(20, 300, 200, 255, 0, 0, "Quit Game");         // Highlighted
                    drawText(20, 300, 300, 255, 128, 0, "Save Current Game"); // Normal
                }
                else {
                    drawText(20, 300, 200, 255, 128, 0, "Quit Game");        // Normal
                    drawText(20, 300, 300, 255, 0, 0, "Save Current Game");  // Highlighted
                }

                if (isKeyPressed(key)) {
                    if ((key == 2 || key == 4)) { // Up or Down key
                       
                        pauseMenuChoice = (pauseMenuChoice == 1) ? 2 : 1; // Toggle selection
                    }
                    else if (key == 5) { // Enter
                       
                        if (pauseMenuChoice == 1) {
                            system("cls"); // Quit Game
                            printMenu(difficultyMenuChoice);
                        }
                        else {
                            saveGameState(x1_ball_c, y1_ball_c, x2_ball_c, y2_ball_c, paddle_x_c, paddle_y_c, array_c, ballSpeedX_c, ballSpeedY_c, score_c, lives_c, difficultyMenuChoice);
                            system("cls");
                            drawText(20, 420, 250, 0, 255, 0, "GAME SAVED");
                           
                            Sleep(1000);
                            system("cls");
                            printMenu(difficultyMenuChoice);
                            break; // Resume game
                        }
                    }
                }
                Sleep(100);
            }
        }

        Sleep(5);

        removeEllipse(x1_ball_c, y1_ball_c, x2_ball_c, y2_ball_c);
        x1_ball_c += ballSpeedX_c;
        x2_ball_c += ballSpeedX_c;
        y1_ball_c += ballSpeedY_c;
        y2_ball_c += ballSpeedY_c;
        drawEllipse(x1_ball_c, y1_ball_c, x2_ball_c, y2_ball_c);

        myLine(829, 60, 829, 362, 255, 0, 0);

        for (int j = 0; j < 90; j++) {
            if (array_c[j][4] == 1) {
                if (x2_ball_c >= array_c[j][0] && x1_ball_c <= array_c[j][2] && y2_ball_c >= array_c[j][1] && y1_ball_c <= array_c[j][3]) {
                    removeBrick(array_c[j][0], array_c[j][1], array_c[j][2], array_c[j][3]);
                    array_c[j][4] = 0; // Mark as destroyed
                    

                    int count = 0;
                    for (int j = 0; j < 90; j++) {
                        if (array_c[j][4] == 1) count++;
                    }

                    if (count == 0) {
                        system("cls");
                        drawText(30, 450, 250, 255, 0, 0, "YOU WON!");
                 
                        Sleep(1000);
                        system("cls");
                        printMenu(difficultyMenuChoice);
                    }

                    bricksDestroyed++;
                    if (difficultyMenuChoice == 2) { // Hard Mode
                        if (bricksDestroyed % 3 == 0) {
                            score_c++;
                        }
                    }
                    else {
                        score_c++;
                    }

                    string tempScore = to_string(score_c);
                    char scoreNum[10];
                    strcpy_s(scoreNum, tempScore.c_str());

                    myRect(10, 450, 200, 600, 0, 0, 0, 0, 0, 0); // Clear old score
                    drawText(20, 30, 500, 255, 0, 128, "Score: ");
                    drawText(20, 150, 500, 255, 0, 0, scoreNum);

                    if (x1_ball_c <= array_c[j][0] || x2_ball_c >= array_c[j][2])
                        ballSpeedX_c = -ballSpeedX_c; // Horizontal bounce
                    else
                        ballSpeedY_c = -ballSpeedY_c; // Vertical bounce

                    break; // Only handle one collision per frame
                }
            }
        }

        if (x1_ball_c <= left_limit) {
            ballSpeedX_c = abs(ballSpeedX_c); // Bounce right
            myLine(829, 60, 829, 362, 255, 0, 0);
        }
        else if (x2_ball_c >= right_limit) {
            ballSpeedX_c = -abs(ballSpeedX_c); // Bounce left
            myLine(829, 60, 829, 362, 255, 0, 0);
        }
        else if (y1_ball_c <= top_limit) {
            ballSpeedY_c = abs(ballSpeedY_c);
        }
        else if (y2_ball_c >= paddle_y_c && x1_ball_c >= paddle_x_c && x2_ball_c <= paddle_x_c + 100) {
            ballSpeedY_c = -abs(ballSpeedY_c);
            drawBox(paddle_x_c, paddle_y_c);
        }
        else if (y2_ball_c >= bottom_limit) {
            // Ball goes below the screen
            lives_c--;
            if (lives_c == 0) { // Game Over
                system("cls");
                drawText(20, 400, 250, 255, 0, 0, "GAME OVER!");
                
                Sleep(1000);
                system("cls");
                drawText(20, 10, 250, 128, 0, 128, "Write Your Name");
                gotoxy(0, 16);
                string name;
                cin >> name;
                ofstream file("scores.txt", ios::app);
                file << name << " " << score_c << endl;
                file.close();
                system("cls");
                printMenu(difficultyMenuChoice);
            }
            else {
                // Reset ball and paddle
                removeEllipse(x1_ball_c, y1_ball_c, x2_ball_c, y2_ball_c);
                removeBox(paddle_x_c, paddle_y_c);

                paddle_x_c = 380;
                paddle_y_c = 340;
                x1_ball_c = 385;
                y1_ball_c = 315;
                x2_ball_c = 407;
                y2_ball_c = 337;

                if (difficulty_c == 1) {
                    ballSpeedX_c = 2;
                    ballSpeedY_c = -2;
                }
                else {
                    ballSpeedX_c = 5;
                    ballSpeedY_c = -5;
                }

                drawBox(paddle_x_c, paddle_y_c);
                drawEllipse(x1_ball_c, y1_ball_c, x2_ball_c, y2_ball_c);

                // Update lives display
                myRect(130, 400, 300, 430, 0, 0, 0);
                string livesStr = to_string(lives_c);
                char livesChar[10];
                strcpy_s(livesChar, livesStr.c_str());
                drawText(20, 150, 400, 255, 128, 0, livesChar);

                Sleep(1000);
                continue; // Skip rest of frame
            }

            system("cls");
            break;
        }

        switch (direction) {

        case 'L':
            // Clear entire paddle region
            myRect(paddle_x_c - 2, paddle_y_c - 2, paddle_x_c + 105, paddle_y_c + 25,
                0, 0, 0, 0, 0, 0);

            if (paddle_x_c > left_limit)
                paddle_x_c -= step_size;

            drawBox(paddle_x_c, paddle_y_c);
            break;


        case 'R':
            // Clear entire paddle region
            myRect(paddle_x_c - 2, paddle_y_c - 2, paddle_x_c + 105, paddle_y_c + 25,
                0, 0, 0, 0, 0, 0);

            if (paddle_x_c + 120 < right_limit)
                paddle_x_c += step_size;

            drawBox(paddle_x_c, paddle_y_c);
            break;
        }
    }
}
void Game(int& lives, int& score, int difficulty) {
    int bricksDestroyed = 0;
    int whichKey = 0;
    srand(static_cast<unsigned int>(time(0)));

    int array[90][5];
    int left_limit = 20, right_limit = 828, top_limit = 60, bottom_limit = 360;
    int paddle_x = 380, paddle_y = 340, step_size = 12;
    char direction = ' ';
    string tempScore;
    char scoreNum[10] = "0";
    string tempString = to_string(lives);
    char charArray[100];
    strcpy_s(charArray, tempString.c_str());

    drawText(20, 30, 400, 255, 128, 0, "Lives: ");
    drawText(20, 150, 400, 255, 128, 0, charArray);
    drawText(20, 30, 500, 255, 0, 128, "Score: ");
    drawText(20, 150, 500, 255, 0, 0, scoreNum);

    int ballSpeedX, ballSpeedY;
    if (difficulty == 1) {
        ballSpeedX = 2;
        ballSpeedY = -2;
    }
    else {
        ballSpeedX = 5;
        ballSpeedY = -5;
    }

    drawText(20, 10, 10, 0, 255, 0, "Breakout Game");
    myRect(left_limit - 2, top_limit - 2, right_limit + 2, bottom_limit + 2, 255, 0, 0);
    drawBox(paddle_x, paddle_y);

    int x1_ball = 385, y1_ball = 315, x2_ball = 407, y2_ball = 337;
    myEllipse(385, 315, 407, 337, 200, 200, 200, 100, 0, 200);

    int i = 0;
    int x1_bricks = 20, x2_bricks = 60, y1_bricks = 60, y2_bricks = 80;
    int j = 0;

    while (i < 90) {
        array[j][0] = x1_bricks;
        array[j][1] = y1_bricks;
        array[j][2] = x2_bricks;
        array[j][3] = y2_bricks;
        array[i][4] = 1;
        myRect(x1_bricks, y1_bricks, x2_bricks, y2_bricks, 0, 0, 70, 250, 100, 0);

        x1_bricks += 45;
        x2_bricks += 45;
        i++;

        if (x2_bricks >= 830) {
            x1_bricks = 20;
            x2_bricks = 60;
            y1_bricks += 30;
            y2_bricks += 30;
        }
        j++;
    }

    Sleep(1000);

    while (whichKey != 7) {
        if (isKeyPressed(whichKey)) {
            switch (whichKey) {
            case 1: direction = 'L'; break;
            case 2: direction = 'U'; break;
            case 3: direction = 'R'; break;
            case 4: direction = 'D'; break;
            }
        }

        if (whichKey == 8) { // Pause
            system("cls");
            int pauseMenuChoice = 1;
            int key = 0;

            while (true) {
                if (pauseMenuChoice == 1) {
                    drawText(20, 300, 200, 255, 0, 0, "Quit Game");         // Highlighted
                    drawText(20, 300, 300, 255, 128, 0, "Save Current Game"); // Normal
                }
                else {
                    drawText(20, 300, 200, 255, 128, 0, "Quit Game");        // Normal
                    drawText(20, 300, 300, 255, 0, 0, "Save Current Game");  // Highlighted
                }

                if (isKeyPressed(key)) {
                    if (key == 2 || key == 4) { // Up/Down
                       
                        pauseMenuChoice = (pauseMenuChoice == 1) ? 2 : 1;
                    }
                    else if (key == 5) { // Enter
                  
                        if (pauseMenuChoice == 1) {
                            system("cls");
                            printMenu(difficultyMenuChoice);
                        }
                        else {
                            saveGameState(x1_ball, y1_ball, x2_ball, y2_ball, paddle_x, paddle_y, array, ballSpeedX, ballSpeedY, score, lives, difficultyMenuChoice);
                            system("cls");
                            drawText(20, 420, 250, 0, 255, 0, "GAME SAVED");
                            
                            Sleep(1000);
                            system("cls");
                            printMenu(difficultyMenuChoice);
                            break;
                        }
                    }
                }
                Sleep(100);
            }
        }

        Sleep(5);

        removeEllipse(x1_ball, y1_ball, x2_ball, y2_ball);
        x1_ball += ballSpeedX;
        x2_ball += ballSpeedX;
        y1_ball += ballSpeedY;
        y2_ball += ballSpeedY;
        drawEllipse(x1_ball, y1_ball, x2_ball, y2_ball);

        myLine(829, 60, 829, 362, 255, 0, 0);

        for (int j = 0; j < 90; j++) {
            if (array[j][4] == 1) {
                if (x2_ball >= array[j][0] && x1_ball <= array[j][2] && y2_ball >= array[j][1] && y1_ball <= array[j][3]) {
                    removeBrick(array[j][0], array[j][1], array[j][2], array[j][3]);
                    array[j][4] = 0;
                    

                    int count = 0;
                    for (int j = 0; j < 90; j++) {
                        if (array[j][4] == 1) count++;
                    }

                    if (count == 0) {
                        system("cls");
                        drawText(30, 450, 250, 255, 0, 0, "YOU WON!");
                        
                        Sleep(1000);
                        system("cls");
                        printMenu(difficulty);
                    }

                    bricksDestroyed++;
                    if (difficultyMenuChoice == 2) {
                        if (bricksDestroyed % 3 == 0) score++;
                    }
                    else {
                        score++;
                    }

                    tempScore = to_string(score);
                    strcpy_s(scoreNum, tempScore.c_str());

                    myRect(10, 450, 200, 600, 0, 0, 0, 0, 0, 0);
                    drawText(20, 30, 500, 255, 0, 128, "Score: ");
                    drawText(20, 150, 500, 255, 0, 0, scoreNum);

                    if (x1_ball <= array[j][0] || x2_ball >= array[j][2])
                        ballSpeedX = -ballSpeedX;
                    else
                        ballSpeedY = -ballSpeedY;

                    break;
                }
            }
        }

        if (x1_ball <= left_limit) {
            ballSpeedX = abs(ballSpeedX);
        }
        else if (x2_ball >= right_limit) {
            ballSpeedX = -abs(ballSpeedX);
        }
        else if (y1_ball <= top_limit) {
            ballSpeedY = abs(ballSpeedY);
        }
        else if (y2_ball >= paddle_y && x1_ball >= paddle_x && x2_ball <= paddle_x + 100) {
            ballSpeedY = -abs(ballSpeedY);
            drawBox(paddle_x, paddle_y);
        }
        else if (y2_ball >= bottom_limit) {
            lives--;
            if (lives == 0) {
                system("cls");
                drawText(20, 400, 250, 255, 0, 0, "GAME OVER!");
                
                Sleep(1000);
                system("cls");
                drawText(20, 10, 250, 128, 0, 128, "Write Your Name");
                gotoxy(0, 16);
                string name;
                cin >> name;
                ofstream file("scores.txt", ios::app);
                file << name << " " << score << endl;
                file.close();
                system("cls");
                printMenu(difficulty);
            }
            else {
                removeEllipse(x1_ball, y1_ball, x2_ball, y2_ball);
                removeBox(paddle_x, paddle_y);

                paddle_x = 380;
                paddle_y = 340;
                x1_ball = 385;
                y1_ball = 315;
                x2_ball = 407;
                y2_ball = 337;

                if (difficulty == 1) {
                    ballSpeedX = 2;
                    ballSpeedY = -2;
                }
                else {
                    ballSpeedX = 5;
                    ballSpeedY = -5;
                }

                drawBox(paddle_x, paddle_y);
                drawEllipse(x1_ball, y1_ball, x2_ball, y2_ball);

                myRect(130, 400, 300, 430, 0, 0, 0);
                string livesStr = to_string(lives);
                char livesChar[10];
                strcpy_s(livesChar, livesStr.c_str());
                drawText(20, 150, 400, 255, 128, 0, livesChar);

                Sleep(1000);
                continue;
            }

            system("cls");
            break;
        }

        switch (direction) {

        case 'L':
            // Clear entire paddle region
            myRect(paddle_x - 2, paddle_y - 2, paddle_x + 105, paddle_y + 25,
                0, 0, 0, 0, 0, 0);

            if (paddle_x > left_limit)
                paddle_x -= step_size;

            drawBox(paddle_x, paddle_y);
            break;


        case 'R':
            // Clear entire paddle region
            myRect(paddle_x - 2, paddle_y - 2, paddle_x + 105, paddle_y + 25,
                0, 0, 0, 0, 0, 0);

            if (paddle_x + 120 < right_limit)
                paddle_x += step_size;

            drawBox(paddle_x, paddle_y);
            break;
        }
    }
}

int main() {
    printMenu(difficultyMenuChoice);
    return 0;
}
