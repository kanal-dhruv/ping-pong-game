#include <iostream>
#include "raylib.h"

struct vector{

	Vector2 pos_x;

	Vector2 pos_y;

	Vector2 ball_pos;

	Vector2 ball_speed;

	Vector2 line1_vert_start;

	Vector2 line1_vert_end;

	Vector2 line2_vert_start;

	Vector2 line2_vert_end;

};

int main(){

	int res_w = 1920;

	int res_h = 1080;

	double radii = 10.5;

	
	InitWindow(res_w, res_h, "ping-pong");

	Rectangle player1 = {50, res_h/2, 10, 150};

	Rectangle player2 = {res_w-player1.x, res_h - player1.y, 10, 150};

	vector v1;

	int p1Score = 0;

	int p2Score = 0;

	v1.pos_x = {res_w/2, 0};

	v1.pos_y = {res_w/2, res_h};

	// v1.line1_vert_start = {0, 0};

	// v1.line1_vert_end = {res_w, 0};

	// v1.line2_vert_start = {0, res_h};

	// v1.line2_vert_end = {res_w, res_h};
	
	v1.ball_pos = {90, 160};

	v1.ball_speed = {res_w / 2, 1000};

	double speed = 1000.0;



	while(!WindowShouldClose()){

		v1.ball_pos.x += v1.ball_speed.x * 	GetFrameTime();

		v1.ball_pos.y += v1.ball_speed.y * GetFrameTime();

		if(IsKeyDown(KEY_W)){
			player1.y -= speed * GetFrameTime();
		}

		if(IsKeyDown(KEY_UP)){
			player2.y -= speed * GetFrameTime();
		}

		if(player1.y < 10) player1.y = 10;

		if(player2.y < 10) player2.y = 10;

		if(IsKeyDown(KEY_S)){
			player1.y += speed * GetFrameTime();
		}

		if(IsKeyDown(KEY_DOWN)){
			player2.y += speed * GetFrameTime();
		}

		if(player1.y + player1.height > res_h - 10) player1.y = res_h - 10 - player1.height;
		

		if(player2.y + player2.height > res_h - 10) player2.y = res_h - 10 - player2.height;

		if(v1.ball_pos.y + radii >= res_h) v1.ball_speed.y = -v1.ball_speed.y;

		if(v1.ball_pos.y - radii <= 0) v1.ball_speed.y = -v1.ball_speed.y;

		if(CheckCollisionCircleRec(v1.ball_pos, radii, player1)){
			v1.ball_speed.x = -v1.ball_speed.x;
		}

		if(CheckCollisionCircleRec(v1.ball_pos, radii, player2)){
			v1.ball_speed.x = -v1.ball_speed.x;
		}

		if(v1.ball_pos.x - radii > res_w){
			
			p1Score++;

			v1.ball_pos.x = res_w/2;

			v1.ball_pos.y = res_h/2;
			
			v1.ball_speed.x = -res_w/2;

			v1.ball_speed.y = -1000;

		} 

		if(v1.ball_pos.x + radii < 0){
			
			p2Score++;

			v1.ball_pos.x = res_w/2;

			v1.ball_pos.y = res_h/2;

			v1.ball_speed.x = res_w/2;

			v1.ball_speed.y = 1000;

		} 
		
		BeginDrawing();

		ClearBackground(BLACK);


		DrawFPS(1800, 50);

		DrawText(TextFormat("Player 1: %i", p1Score), res_w/4.5, 50, 50, WHITE);

		DrawText(TextFormat("Player 2: %i", p2Score), res_w/1.5, 50, 50, WHITE);
		
		DrawCircleV(v1.ball_pos, radii, PINK);

		DrawLineDashed(v1.pos_x, v1.pos_y,60, 10, WHITE);

		// DrawLineV(v1.line1_vert_start, v1.line1_vert_end, WHITE);

		// DrawLineV(v1.line2_vert_start, v1.line2_vert_end, WHITE);

		DrawRectangleRec(player1, WHITE);

		DrawRectangleRec(player2, WHITE);


		

		EndDrawing();



	}

}
