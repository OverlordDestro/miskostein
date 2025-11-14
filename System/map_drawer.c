
#include "main.h"

#include "map_drawer.h"
#include "kbd.h"
#include "LED.h"
#include "stdint.h"
#include "math.h"
#include "joystick.h"

#include "t_gun.ppm"
#include "t_brickWall.ppm"
#include "t_wall.ppm"
#include "t_flag.ppm"
#include "t_wood.ppm"
#include "t_floor.ppm"
#include "hitler_sprite.ppm"

#include "DBGTimer.h"

int f32_to_q31(float input){
	const float Q31_MAX_F = 0x0.FFFFFFp0F;
	const float Q31_MIX_F = -1.0F;
	return (int)roundf(scalbnf(fmaxf(fminf(input, Q31_MAX_F), Q31_MIX_F), 31));
}

float q31_to_f32(int x)
{
	float out = ldexpf((int32_t) x, -31);
	return out;
}

void cordic_init(void)
{
	LL_CORDIC_Config(CORDIC,
	LL_CORDIC_FUNCTION_COSINE, /* cosine function */
	LL_CORDIC_PRECISION_6CYCLES, /* max precision for q1.31 cosine */
	LL_CORDIC_SCALE_0, /* no scale */
	LL_CORDIC_NBWRITE_1, /* One input data: angle. Second input data (modulus) is 1 after cordic reset */
	LL_CORDIC_NBREAD_2, /* Two output data: cosine, then sine */
	LL_CORDIC_INSIZE_32BITS, /* q1.31 format for input data */
	LL_CORDIC_OUTSIZE_32BITS);
}

void cordic_calc(float a, float *sinx, float *cosx)
{
	int32_t inp = f32_to_q31(fmod(a, 2.0f*M_PI) / (2.0f * M_PI)) << 1;
	LL_CORDIC_WriteData(CORDIC,inp);
	*cosx = q31_to_f32(LL_CORDIC_ReadData(CORDIC));
	*sinx = q31_to_f32(LL_CORDIC_ReadData(CORDIC));
}


// Iz 4.73 ms -> 0.649 ms
void drawGun()
{

	float scale = 1.0f / 2.0f;
	int tx_step = 1.0f / scale;
	int ty_step = 1.0f / scale;

	for (int y = 0;y < 128;y+=ty_step)
	{
		for (int x = 0;x < 128;x+=tx_step)
		{

			int pixel = (y*128 + x) * 3;
			int red = t_guns[pixel + 0];
			int green = t_guns[pixel + 1];
			int blue = t_guns[pixel + 2];

			//	OPTIMIZACIJA MJ (4.73 ->1.76 ms)
			//if ((float)(red+green+blue)/765 < 0.9)
			if ((red+green+blue) < 688)
			{

				// OPTIMIZACIJA MJ 1.76 ms -> 0.724 ms
				int gun_x = ((width/2 - 32)*s_height/height +s_offset) + (x*s_height)/(2*height);
				int gun_y = (height - 64 + 8)*s_height/height + (y*s_height)/(height*2);

				/*
				int gun_y = height - 128*scale + (int)((float)y / ty_step) + 8;
				int gun_x = width/2 - 128*scale/2 + (int)((float)x / tx_step);
				gun_y *= s_scale;
				gun_x *= s_scale;
				gun_x += s_offset;
				*/
				narisi_velik_kvadrat(gun_x, gun_y, create_rgb(red, green, blue));
			}
		}
	}
}

// Iz 54.07 -> 25.67 ms
void drawMap()
{

	float dx = 0, dy = 0, d1 = 10000, d2 = 10000, rvx = 0, rvy = 0, dof = 0, rhx = 0, rhy = 0,d = 0, rx= 0, ry=0;
	int wx = 0, wy = 0;
	int pyi, pxi;
	float sinx, cosx, sinx1, cosx1;


	KBD_scan();

#ifdef USE_CORDIC
	cordic_init();
#endif

	// 35.8->35.67 ms
	int jx=JOY_get_axis_position(X);
	int jy=JOY_get_axis_position(Y);

	//MOVE PLAYER
	// popravek MJ za proporcionalen odziv joysticka
	if (jy < 30)
	{
		if(jx < 40) angle += 0.005*(40-jx);
		if(jx > 60) angle -= 0.005*(jx-60);
	}else
	{
		if(jx < 40) angle -= 0.005*(40-jx);
		if(jx > 60) angle += 0.005*(jx-60);
	}

	if (angle < 0) angle = 2 * M_PI;
	else if (angle > 2 * M_PI) angle = 0;


	//POGLEJ A SE PLAYER LAHKO PREMAKNE
	int fCheck = 5;
	int fCheckX = 0, fCheckY = 0;



	// OPTIMIZACIJA MJ - se ne pozna, ker se izvede samo enkrat
/*
	if (cosf(angle) < 0) fCheckX = -fCheck;
	else fCheckX = fCheck;
	if (sinf(angle) < 0) fCheckY = -fCheck;
	else fCheckY = fCheck;
*/

	if (angle>M_PI_2 && angle<3*M_PI_2) fCheckX = -fCheck;
		else fCheckX = fCheck;
	if (angle > M_PI) fCheckY = -fCheck;
		else fCheckY = fCheck;

#ifdef USE_CORDIC
	cordic_calc(angle, &sinx, &cosx);
#else
	sinx = sinf(angle);
	cosx = cosf(angle);
#endif

	// OPTIMIZACIJA MJ - 55 ms -> 54.1 ms
	pyi = (int)py;
	pxi = (int)px;

	if (jy > 60) {
		if(map[pyi / 10][(pxi + fCheckX) / 10] == 0) px += (jy-60) * cosx / 16;
		if (map[(pyi + fCheckY) / 10][pxi/ 10] == 0) py += (jy-60) * sinx / 16;
		//LED_on(LED0);
	}else LED_off(LED0);
	if (jy < 30) {
		if (map[pyi / 10][(pxi - fCheckX) / 10] == 0) px += -(30-jy)  * cosx / 10;
		if (map[(pyi - fCheckY) / 10][pxi / 10] == 0) py += -(30-jy)  * sinx / 10;
		//LED_on(LED0);
	}else LED_off(LED0);

	pyi = (int)py;
	pxi = (int)px;

	//DA LAHKO IGRALEC ODPRE VRATA
	float roka = 6;

	// OPTIMIZACIJA MJ (se nič ne pozna)
	int rokaPosX = (int)(px + roka * cosx)/Blocksize;
	int rokaPosY = (int)(py + roka * sinx)/Blocksize;


	if (!KBD_get_button_state(BTN_OK) && map[rokaPosY][rokaPosX] == 3) map[rokaPosY][rokaPosX] = 0;

	// FOR ZANKA, ki vzame večino časa!!!
	// OPTIMIZACIJA MJ int z (se ne pozna)
	for (int z = -30;z < 30;z++)
	{ //LOOPEJ OD - 30STOPINJ DO 30 STOPINJ
		// optimizacija MJ float->int (49.3->49.1) ms
		int vmt = 0, hmt = 0; //HORIZONTALNA IN VERTIKALNA ŠTEVILKA STENE DA VEM KATERO TEKSTURO NARISAT
		float zf = (float)z* DEGREE;
		float newAngle = zf + angle;
		if (newAngle < 0) newAngle += 2 * M_PI;
		else if (newAngle > 2 * M_PI) newAngle -= 2 * M_PI;


		//GLEJ GOR PA DOL
		// OPTIMIZACIJA MJ (se nič ne pozna)
		float nTan = tanf(newAngle);
		float aTan = 1 / nTan;

		dof = 0;
		if (newAngle >= M_PI) { //GLEDA GOR
			rvy = pyi - (pyi % Blocksize) - 0.0001;
			rvx = (py - rvy) * -aTan + px;
			dy = -Blocksize;
			dx = dy * aTan;
		}
		else if (newAngle < M_PI) {  //GLEDA DOL
			rvy = pyi - (pyi % Blocksize) + Blocksize;
			rvx = (py - rvy) * -aTan + px;
			dy = Blocksize;
			dx = dy * aTan;
		}
		else if (newAngle == 0 || newAngle == M_PI) { // GLEDA  CIST LECVO ALPA CIST DESNO
			rvx = px;
			rvy = py;
			dof = 15;
		}

		// OPTIMIZACIJA MJ 15->10 (53.6 ms -> 53.3 ms)
		while (dof < 10)
		{ //PREVER ALI SE KAM ZALETI V 15 KORAKIH
			wx = rvx / Blocksize;
			wy = rvy / Blocksize;
			if (wx > -1 && wx < sizeof(map)/sizeof(map[0]) && wy > -1 && wy < sizeof(map)/sizeof(map[0]) && map[wy][wx] != 0)
			{
				dof = 10;
				vmt = map[wy][wx];
			}
			else {
				rvx += dx;
				rvy += dy;
				dof++;
			}
		}

		// OPTIMIZACIJA MJ (54.1 ->53.6)
		d1 = (px - rvx) * (px - rvx) + (py - rvy) * (py - rvy);


		//GLEJ LEVO PA DESNO
		dof = 0;

		if (newAngle >= ((3 * M_PI) / 2) || newAngle <= M_PI / 2) { //GLEDA DESNO
			rhx = pxi - (pxi % Blocksize) + Blocksize;
			rhy = (px - rhx) * -nTan + py;
			dx = Blocksize;
			dy = dx * nTan;
		}
		else if (newAngle > M_PI / 2 && newAngle < (3 * M_PI) / 2) {  //GLEDA LEVO
			rhx = pxi - (pxi % Blocksize) - 0.0001;
			rhy = (px - rhx) * -nTan + py;
			dx = -Blocksize;
			dy = dx * nTan;
		}
		else if (newAngle == M_PI / 2 || newAngle == (3 * M_PI) / 2) {
			rhx = px;
			rhy = py;
			dof = 15;
		}
		// OPTIMIZACIJA MJ 15->10 (53.6 ms -> 53.3 ms)
		while (dof < 10) { //PREVERI ALI SI SE ZALETU V 15 KORAKIH
			wx = rhx / Blocksize;
			wy = rhy / Blocksize;
			if (wx > -1 && wx < sizeof(map)/sizeof(map[0]) && wy > -1 && wy < sizeof(map)/sizeof(map[0]) && map[wy][wx] != 0) {
				dof = 10;
				hmt = map[wy][wx];
			}
			else {
				rhx += dx;
				rhy += dy;
				dof++;
			}
		}
		// OPTIMIZACIJA MJ  (54.1 ->53.6)
		d2 = (px - rhx) * (px - rhx) + (py - rhy) * (py - rhy);

		//NARIŠI ZARKE IN 3D MAPO

		// OPTIMIZACIJA MJ float -> int   48.8 ->48.6
		uint8_t shade = 1;
		//glLineWidth(2);
		if (d1 > d2) {
			//glColor3f(1, 1, 1);
			//line(px, py, rhx, rhy);
			d = sqrt(d2); // OPTIMIZACIJA MJ  (54.1 ->53.6)
			shade = 2;
			rx = rhx;
			ry = rhy;
		}
		else {
			//glColor3f(255 / 255, 109 / 255, 119 / 255);
			//line(px, py, rvx, rvy);
			d = sqrt(d1); // OPTIMIZACIJA MJ  (54.1 ->53.6)
			rx = rvx;
			ry = rvy;
			hmt = vmt; //DA SE OBARVAJO VSE STRANI
		}

		//NARIŠI STENE
		float lineH = (Blocksize * 100) / (d * cosf(zf)); //POPRAVI FISHEYE
		float ty_step = 32.0f / (float)lineH; //ZATO DA SE TEKSTURA ENAKOMERNO PORAZDELI
		float ty_offset = 0; //ZATO DA SE TEKSTURE LEPO PORAZDELIJO
		if (lineH > height) {
			ty_offset = (lineH - height) / 2.0f;
			lineH = height;
		}
		float lineOff = 50 - lineH / 2;
		float ty = ty_offset * ty_step; //+ (hmt - 1) * 32;
		float scale = (float)Blocksize / 32.0f;

		float tx = 0;

		if (shade == 1)
		{
			tx = (int) (rx / scale) % 32;
			//tx = fmodf(rx / scale, 32); - ni boljse
			if (newAngle < 2 * M_PI) tx = 31 - tx;
		}
		else
		{
			tx = (int)(ry / scale) % 32;
			//tx = fmodf(ry / scale, 32); - ni boljse
			if (newAngle > M_PI / 2 && newAngle < (3 * M_PI) / 2) tx = 31 - tx;
		}

		//glPointSize(25);
		//glBegin(GL_POINTS);
		for (int j = 0;j < lineH;j++) {

			int pixel = ((int)ty * 32 + (int)tx) * 3;
			//cout << pixel << endl;
			int red = 0, blue = 0, green = 0;
			switch (hmt)
			{
			case 1:	// OPTIMIZACIJA MJ int (49.3-49.0 ms)
				red = t_brickWall[pixel ++] / shade;
				green = t_brickWall[pixel ++] / shade;
				blue = t_brickWall[pixel] / shade;
				break;
			case 2:
				red = t_wall[pixel ++] / shade;
				green = t_wall[pixel ++] / shade;
				blue = t_wall[pixel] / shade;
				break;
			case 3:
				red = t_wood[pixel ++] / shade;
				green = t_wood[pixel ++] / shade;
				blue = t_wood[pixel] / shade;
				break;

			default:
				break;
			}

			// OPTIMIZACIJA MJ 49.03 -> 48.77
			int wallx = (z+30)*width*s_scale/60+s_offset;
			int wally = (lineOff + j)*s_scale;

			narisi_velik_kvadrat_stene(wallx, wally, create_rgb(red, green, blue));
			ty += ty_step;
		}
		//glEnd();

		//NARIŠI TLA IN STROP
		//glPointSize(25);
		//glBegin(GL_POINTS);

		// zanka, ki vzame največ časa - 31.8 ms
		for (int y = lineOff + lineH;y < height;y++) {
			float dy = y - (height / 2.0f);
			float floorAngle = (angle - newAngle);
			if (floorAngle < 0) floorAngle += 2 * M_PI;
			else if (floorAngle > 2 * M_PI) floorAngle -= 2 * M_PI;

			#ifdef USE_CORDIC
				cordic_calc(floorAngle, &sinx, &cosx);
				cordic_calc(newAngle, &sinx1, &cosx1);
			#else
				cosx = 57.735 * 32/(cosf(floorAngle)*dy);
				//cosx = cosf(floorAngle);
				sinx1 = sinf(newAngle);
				cosx1 = cosf(newAngle);
			#endif

			// OPTIMIZACIJA MJ 35.7 -> 25.1 ms
			//floorAngle = cosf(floorAngle);
			//tx = px / 0.3 + cosf(newAngle) * 49 * 32 / dy / cosf(floorAngle);
			//ty = py / 0.3 + sinf(newAngle) * 49 * 32 / dy / cosf(floorAngle);

			tx = px * 3 + cosx1 * cosx;
			ty = py * 3 + sinx1 * cosx;


			// OPTIMIZACIJA MJ (se ne pozna)
			int txi=(int)(tx);
			int tyi=(int)(ty);

			int pixel = ((tyi & 31) * 32 + (txi&31)) * 3;
			//OPTIMIZACIJA MJ (*0.7)  48.3 - > 43.8 ms
			int red = (t_floor[pixel++] * 179) / 256;
			int green = (t_floor[pixel++] * 179) / 256;
			int blue = (t_floor[pixel] * 179) / 256;
			//glColor3ub(red, green, blue);
			//glVertex2i((float)(z + 30)* width / 60, y);

			// OPTIMIZACIJA JM (uporaba integer)	53.3->49.2 ms
			int tlax = ((z+30)*s_height*width)/(60*height) +s_offset;
			int tlay = y*s_height/height;


			//int tlax = (int)((float)(z+30)*width/60);
			//int tlay = y;

			//tlax *= s_scale;
			//tlax += s_offset;

			//tlay *= s_scale;


			narisi_velik_kvadrat_stene(tlax, tlay, create_rgb(red, green, blue));

			//UG_FillFrame(tlax, tlay, tlax, tlay, create_rgb(red, green, blue));

			//NARISI STROP
			pixel = ((tyi & 31) * 32 + (txi & 31)) * 3;
			//OPTIMIZACIJA MJ (*0.7)  43.8 - > 36.8 ms
			red = (t_wall[pixel ++] * 179) / 256;
			green = (t_wall[pixel ++] * 179) / 256;
			blue = (t_wall[pixel] * 179) / 256;
			//glColor3ub(red, green, blue);
			//glVertex2i((float)(z + 30)* width / 60,height -  y);

			// OPTIMIZACIJA JM (uporaba integer)	53.3->49.2 ms
			int stropx = ((z+30)*s_height*width)/(60*height) + s_offset;
			int stropy = ((height - y)*s_height)/height;


			//int stropx = (int)((float)((z+30)*width)/60);
			//int stropy = height - y;

			//stropx *= s_scale;
			//stropx += s_offset;

			//stropy *= s_scale;


			narisi_velik_kvadrat_stene(stropx, stropy, create_rgb(red, green, blue));

		}

	}
}
