/*
author:Alaso_shuang
Time:2025.11.17
*/

#include <stdio.h>
#include <raylib.h>
#include <string.h>
#define fps 60
#define ge 240
#define windows_height 800
#define windows_width 600
#define xoffset (windows_height - (ge * 3)) / 2
#define yoffset (windows_width - (ge * 3)) / 2
#define col 3
#define row 3
#define PIECE_SIZE 80
Texture2D text[2];

enum Piece
{
	P_NONE,
	P_X,
	P_R
};
//枚举玩家
enum Num AI = P_R;
enum Num player = P_X;
enum Piece status = P_NONE;
int MAP[row][col] = {	
						{ 0,0,0 },
						{ 0,0,0 },
						{ 0,0,0 },
					};
void loadPic()
{
	text[0] = LoadTexture("C:/Users/Alaso/Desktop/cha2.png");
	text[1] = LoadTexture("C:/Users/Alaso/Desktop/gou2.png");

	if (!IsTextureValid(text[0]) || !IsTextureValid(text[1]))
	{
		printf("Load failed!\n");
		return;
	}
	AI = GetRandomValue(P_R, P_X);

}

void drawge()
{
	int x1 = xoffset, y1 = yoffset;
	for (int i = 1; i < 3; i++)
	{
		Vector2 v1_start = { x1, y1 + i * ge };
		Vector2 v2_start = { x1 + i * ge, y1 };
		Vector2 v1_end = { x1 + 3 * ge, y1 + i * ge };
		Vector2 v2_end = { x1 + i * ge, y1 + 3 * ge };
		/*DrawLine(x1, y1 + i * ge , x1 + 3 * ge, y1 + i * ge, BLUE);
		DrawLine(x1 + i * ge, y1, x1 + i * ge, y1 + 3 * ge, BLUE);*/
		DrawLineEx(v1_start, v1_end, 10, BLUE);
		DrawLineEx(v2_start, v2_end, 10, BLUE);
	}

	for (int j = 0; j < row; j++)
	{
		for (int k = 0; k < col; k++)
		{
			//求当前格子左上角坐标
			int x = k * ge + x1;
			int y = j * ge + y1;
			if (MAP[j][k] == 1) DrawTexture(text[0], x, y, WHITE);
			else if(MAP[j][k] == 2)DrawTexture(text[1], x, y, WHITE);
		}
	}
}
void UPdate()
{
	if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
	{
		int x = (GetMouseX() - xoffset) / ge;
		int y = (GetMouseY() - yoffset) / ge;
		//边界条件判断
		printf("%d\n", x);
		printf("%d\n", y);
		if (x >= 0 && x <= row && y >= 0 && y <= col && MAP[x][y] == P_NONE)
		{
			MAP[x][y] = AI;
			AI = AI == P_R ? P_X : P_R;
		}
	}
}

int judge()
{
	//横向比较
	for (int i = 0; i < row; i++)
	{
		if (MAP[i][0] == MAP[i][1] && MAP[i][1] == MAP[i][2]) return MAP[i][0];
	}
	//纵向比较
	for (int j = 0; j < col; j++)
	{
		if (MAP[0][j] == MAP[1][j] && MAP[1][j] == MAP[2][j]) return MAP[0][j];
	}
	//斜向比较  
	if (MAP[0][0] == MAP[1][1] && MAP[1][1] == MAP[2][2]) return MAP[0][0];
	if (MAP[2][0] == MAP[1][1] && MAP[1][1] == MAP[0][2]) return MAP[2][2];
	return P_NONE;
}
int main()
{
	InitWindow(900, 850, "Alaso_shuang");
	Color c = { 123,124,127 };
	loadPic();
;	SetTargetFPS(fps);
	while (!WindowShouldClose())
	{
		UPdate();
		BeginDrawing();
		ClearBackground(c);
		DrawFPS(0,0);
		//DrawTexture(text[0], 3, 3, WHITE);
		//DrawTexture(text[1], text[0].width, 0, WHITE);
		drawge();
		enum Piece p = judge();
		if (p == P_X)
		{
			DrawText("You win!", 0, 0, 36, GREEN);
		}
		else if (p == P_R)
		{
			DrawText("AI win!", 0, 0, 36, GREEN);
		}
		EndDrawing();
	}
	memset(MAP[3][3], 0, sizeof(MAP));
	CloseWindow();
	return 0;
}