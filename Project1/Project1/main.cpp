#include <iostream>
#include <vector>
#include <deque>
#include <conio.h>
#include <Windows.h>
#include <cstdlib>
#include <ctime>

enum CellType {
	EMPTY = 0,
	WALL = 1,
	SNAKE = 2,
	APPLE = 3,
};

enum Direction {
	UP = 0,
	DOWN = 1,
	LEFT = 2,
	RIGHT = 3,
};

struct Point
{
	int x;
	int y;
	Point(int _x, int _y) :x(_x), y(_y) {}
};
//生成苹果
void spawnApple(std::vector<std::vector<int>>& map) {
	while (true) {
		int randX = rand() % 20;
		int randY = rand() % 20;
		if (map[randY][randX] == EMPTY) {
			map[randY][randX] = APPLE;
			break;
		}
	}
}
//打印地图
void render(const std::vector<std::vector<int>>& map , int score) {
	std::cout << "----------" << score << "----------" << std::endl;
	for (int i = 0;i < 20;i++) {
		for (int j = 0;j < 20;j++) {
			int res = map[i][j];
			switch (res) {
			case EMPTY:
				std::cout << " " << "";
				break;
			case WALL:
				std::cout << "#" << "";
				break;
			case SNAKE:
				std::cout << "0" << "";
				break;
			case APPLE:
				std::cout << "$" << "";
				break;
			}
		}
		std::cout << std::endl;
	}
}
//重置光标
void setCursorPosition(int x, int y) {
	COORD coord;
	coord.X = x;
	coord.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

//隐藏光标
void hideCursor() {
	CONSOLE_CURSOR_INFO cursorInfo;
	cursorInfo.bVisible = false;
	cursorInfo.dwSize = 1;
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

int main() {
	srand((unsigned)time(NULL));
	hideCursor();
	std::vector<std::vector<int>> map(20, std::vector<int>(20, EMPTY));
	for (int i = 0;i < 20;i++) {
		for (int j = 0;j < 20;j++) {
			if (i == 0 || j == 0 || i == 19 || j == 19) map[i][j] = WALL;
		}
	}
	std::deque<Point> Snake;
	Snake.push_back(Point(10, 10));
	Snake.push_back(Point(11, 10));
	Snake.push_back(Point(12, 10));
	for (int i = 0;i < Snake.size();i++) {
		map[Snake[i].y][Snake[i].x] = SNAKE;
	}
	int score = 0;
	render(map,score);
	int dirNow = LEFT;
	spawnApple(map);
	while (true) {
		if (_kbhit()) {
			char input = _getch();
			if (input == 'w' && dirNow != DOWN) dirNow = UP;
			if (input == 's' && dirNow != UP) dirNow = DOWN;
			if (input == 'a' && dirNow != RIGHT) dirNow = LEFT;
			if (input == 'd' && dirNow != LEFT) dirNow = RIGHT;
		}
		Point newHead = Snake.front();
		switch (dirNow) {
		case UP:
			newHead.y -= 1;
			break;
		case DOWN:
			newHead.y += 1;
			break;
		case LEFT:
			newHead.x -= 1;
			break;
		case RIGHT:
			newHead.x += 1;
			break;
		}
		if (map[newHead.y][newHead.x] == WALL || map[newHead.y][newHead.x] == SNAKE) break;
		bool ateApple = (map[newHead.y][newHead.x] == APPLE);
		map[newHead.y][newHead.x] = SNAKE;
		Snake.push_front(newHead);
		if (ateApple) {
			spawnApple(map);
			score++;
		}
		else {
			map[Snake.back().y][Snake.back().x] = EMPTY;
			Snake.pop_back();
		}
		int delay = 1000 / (10 + score);
		setCursorPosition(0, 0);
		render(map,score);
		Sleep(delay);
	}
	system("pause");
	std::cout << "Game Over" << std::endl;
	return 0;
}