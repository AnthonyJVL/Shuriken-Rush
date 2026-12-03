// ============================================
// SHURIKEN RUSH - The Ninja Challenge
// Created and Developed by Anthony Villamediana
// Version: 1.0
// Release Year: 2026
// Developed using C++ and Raylib
// ============================================

#include "raylib.h"
#include <cmath>
#include <fstream>

// Generate sound effects
Sound CreateTone(float frequency, float duration)
{
	const int sampleRate = 44100;
	int sampleCount = (int)(sampleRate * duration);

	short* samples = new short[sampleCount];

	for (int i = 0; i < sampleCount; i++)
	{
		float time = (float)i / sampleRate;
		float fade = 1.0f - (float)i / sampleCount;

		samples[i] = (short)(
			sinf(2.0f * PI * frequency * time)
			* 12000 * fade
			);
	}

	Wave wave = {};
	wave.frameCount = sampleCount;
	wave.sampleRate = sampleRate;
	wave.sampleSize = 16;
	wave.channels = 1;
	wave.data = samples;

	Sound sound = LoadSoundFromWave(wave);

	delete[] samples;

	return sound;
}

// Generate metallic blade impact
Sound CreateMetalHit()
{
	const int sampleRate = 44100;
	const float duration = 0.65f;

	int sampleCount = (int)(sampleRate * duration);
	short* samples = new short[sampleCount];

	for (int i = 0; i < sampleCount; i++)
	{
		float t = (float)i / sampleRate;

		float impact =
			sinf(2.0f * PI * 180 * t)
			* expf(-45.0f * t);

		float metal =
			sinf(2.0f * PI * 2800 * t)
			+ 0.6f * sinf(2.0f * PI * 4200 * t)
			+ 0.3f * sinf(2.0f * PI * 6100 * t);

		metal *= expf(-12.0f * t);

		float scrape =
			sinf(2.0f * PI *
				(1800 * t - 900 * t * t))
			* expf(-20.0f * t);

		float sound =
			impact * 0.4f +
			metal * 0.3f +
			scrape * 0.3f;

		samples[i] = (short)(sound * 18000);
	}

	Wave wave = {};
	wave.frameCount = sampleCount;
	wave.sampleRate = sampleRate;
	wave.sampleSize = 16;
	wave.channels = 1;
	wave.data = samples;

	Sound sound = LoadSoundFromWave(wave);

	delete[] samples;

	return sound;
}


// Generate different music for each level
Sound CreateBackgroundMusic(int level)
{
	const int sampleRate = 44100;

	float melodies[3][16] = {
		// Level 1 - Calm Japanese melody
		{
			261.63f, 293.66f, 349.23f, 392.00f,
			440.00f, 392.00f, 349.23f, 293.66f,
			261.63f, 349.23f, 440.00f, 523.25f,
			440.00f, 392.00f, 293.66f, 261.63f
		},

		// Level 2 - Fast bamboo melody
		{
			329.63f, 392.00f, 440.00f, 523.25f,
			440.00f, 392.00f, 329.63f, 293.66f,
			392.00f, 440.00f, 587.33f, 523.25f,
			440.00f, 392.00f, 293.66f, 329.63f
		},

		// Level 3 - Dark battle melody
		{
			146.83f, 174.61f, 220.00f, 233.08f,
			220.00f, 174.61f, 146.83f, 130.81f,
			146.83f, 220.00f, 293.66f, 233.08f,
			220.00f, 174.61f, 130.81f, 146.83f
		}
	};

	float bpm = 80.0f;

	if (level == 2)
		bpm = 120.0f;

	if (level == 3)
		bpm = 160.0f;

	float noteDuration = 60.0f / bpm;

	const int noteCount = 16;

	int samplesPerNote =
		(int)(sampleRate * noteDuration);

	int sampleCount =
		samplesPerNote * noteCount;

	short* samples = new short[sampleCount];

	for (int n = 0; n < noteCount; n++)
	{
		float frequency = melodies[level - 1][n];

		for (int i = 0; i < samplesPerNote; i++)
		{
			float t = (float)i / sampleRate;

			float attack = fminf(t / 0.02f, 1.0f);
			float fade = expf(-5.0f * t);

			// Main melody
			float melody =
				sinf(2.0f * PI * frequency * t)
				+ 0.3f * sinf(
					4.0f * PI * frequency * t);

			melody *= fade * attack;

			// Bass
			float bass =
				sinf(2.0f * PI *
					(frequency / 2.0f) * t)
				* expf(-3.0f * t) * attack;

			// Drum sound
			float drum =
				sinf(2.0f * PI *
					(100.0f * t - 60.0f * t * t))
				* expf(-25.0f * t);

			float music = melody * 0.5f;

			if (level == 1)
			{
				music += bass * 0.1f;
			}
			else if (level == 2)
			{
				music += bass * 0.25f;
				music += drum * 0.25f;
			}
			else if (level == 3)
			{
				music += bass * 0.4f;
				music += drum * 0.5f;
			}

			samples[n * samplesPerNote + i] =
				(short)(music * 10000);
		}
	}

	Wave wave = {};
	wave.frameCount = sampleCount;
	wave.sampleRate = sampleRate;
	wave.sampleSize = 16;
	wave.channels = 1;
	wave.data = samples;

	Sound music = LoadSoundFromWave(wave);

	delete[] samples;

	return music;
}



int main()
{
	InitWindow(800, 600, "Shuriken Rush");

	// Initialize audio
	InitAudioDevice();

	bool audioReady = IsAudioDeviceReady();

	Sound jumpSound = {};
	Sound scoreSound = {};
	Sound hitSound = {};
	Sound levelMusic[3] = {};
	int currentMusicLevel = 1;
	Sound unlockSound = {};

	if (audioReady)
	{
		TraceLog(LOG_INFO, "AUDIO WORKING");

		jumpSound = CreateTone(600, 0.12f);
		scoreSound = CreateTone(1200, 0.35f);
		hitSound = CreateMetalHit();
		unlockSound = CreateTone(1500, 0.8f);
		SetSoundVolume(unlockSound, 0.7f);

		SetSoundVolume(jumpSound, 0.4f);
		SetSoundVolume(scoreSound, 0.9f);
		SetSoundVolume(hitSound, 0.9f);

		SetMasterVolume(1.0f);

		// Initialize music for all levels
		for (int i = 0; i < 3; i++)
		{
			levelMusic[i] = CreateBackgroundMusic(i + 1);

			SetSoundVolume(levelMusic[i], 0.35f);
		}

		PlaySound(levelMusic[0]);
	}
	else
	{
		TraceLog(LOG_WARNING, "AUDIO NOT WORKING");
	}

	SetTargetFPS(60);

	// Player variables
	float playerX = 200;
	float playerY = 300;

	float velocity = 0;
	float gravity = 750;
	float jumpForce = -340;
	float rotation = 0;
	float menuRotation = 0;

	// Trail variables
	const int trailLength = 20;
	Vector2 trail[trailLength] = {};

	// Obstacle variables
	float obstacleX = 800;
	float obstacleSpeed = 200;
	float obstacleWidth = 80;
	float gapY = 300;
	float gapSize = 200;

	// Enemy variables
	float enemyX = 950;
	float enemyY = 300;
	float enemySpeed = 280;
	float enemyRotation = 0;
	float enemyRadius = 20;

	// Game variables
	bool gameOver = false;
	bool gameStarted = false;
	bool paused = false;

	// Settings variables
	bool settingsOpen = false;
	int selectedSetting = 0;

	float masterVolume = 1.0f;
	float musicVolume = 0.35f;
	float effectsVolume = 0.90f;

	// Load saved settings
	std::ifstream settingsFile("settings.txt");

	if (settingsFile.is_open())
	{
		settingsFile >> masterVolume;
		settingsFile >> musicVolume;
		settingsFile >> effectsVolume;

		settingsFile.close();
	}

	masterVolume = fmaxf(0.0f, fminf(masterVolume, 1.0f));
	musicVolume = fmaxf(0.0f, fminf(musicVolume, 1.0f));
	effectsVolume = fmaxf(0.0f, fminf(effectsVolume, 1.0f));
	int score = 0;
	int highScore = 0;

	// Load saved high score
	std::ifstream saveFile("highscore.txt");

	if (saveFile.is_open())
	{
		saveFile >> highScore;
		saveFile.close();
	}

	int level = 1;

	// Level selection variables
	int unlockedLevel = 1;
	int selectedLevel = 1;
	int startingLevel = 1;
	int levelScore = 0;
	bool levelSelection = false;

	// Level unlock animation
	float unlockTimer = 0.0f;
	int newUnlockedLevel = 0;
	bool obstaclePassed = false;

	// Load unlocked levels
	std::ifstream progressFile("progress.txt");

	if (progressFile.is_open())
	{
		progressFile >> unlockedLevel;
		progressFile.close();
	}

	if (unlockedLevel < 1 || unlockedLevel > 3)
	{
		unlockedLevel = 1;
	}


	// Main game loop
	while (!WindowShouldClose())
	{
		float dt = 1.0f / 60.0f;
		menuRotation += 90 * dt;

		// Update unlock animation
		if (unlockTimer > 0.0f && !paused)
		{
			unlockTimer -= dt;
		}

		// Dynamic background music
		if (audioReady)
		{
			int desiredMusicLevel = gameStarted ? level : 1;

			// Change music when the level changes
			if (currentMusicLevel != desiredMusicLevel)
			{
				StopSound(levelMusic[currentMusicLevel - 1]);

				currentMusicLevel = desiredMusicLevel;

				PlaySound(levelMusic[currentMusicLevel - 1]);
			}

			// Repeat current music
			if (!IsSoundPlaying(levelMusic[currentMusicLevel - 1]))
			{
				PlaySound(levelMusic[currentMusicLevel - 1]);
			}
		}

		// Open settings
		if (!settingsOpen &&
			((!gameStarted && !levelSelection) || paused) &&
			IsKeyPressed(KEY_O))
		{
			settingsOpen = true;
			selectedSetting = 0;
		}

		// Settings controls
		if (settingsOpen)
		{
			// Navigate settings
			if (IsKeyPressed(KEY_UP) && selectedSetting > 0)
			{
				selectedSetting--;
			}

			if (IsKeyPressed(KEY_DOWN) && selectedSetting < 2)
			{
				selectedSetting++;
			}

			// Select volume to adjust
			float* selectedVolume = &masterVolume;

			if (selectedSetting == 1)
				selectedVolume = &musicVolume;

			if (selectedSetting == 2)
				selectedVolume = &effectsVolume;

			// Adjust volume
			if (IsKeyPressed(KEY_RIGHT))
			{
				*selectedVolume += 0.05f;
			}

			if (IsKeyPressed(KEY_LEFT))
			{
				*selectedVolume -= 0.05f;
			}

			*selectedVolume = fmaxf(0.0f,
				fminf(*selectedVolume, 1.0f));

			// Reset default settings
			if (IsKeyPressed(KEY_D))
			{
				masterVolume = 1.0f;
				musicVolume = 0.35f;
				effectsVolume = 0.90f;
			}

			// Save and return
			if (IsKeyPressed(KEY_BACKSPACE))
			{
				std::ofstream settingsSave("settings.txt");

				if (settingsSave.is_open())
				{
					settingsSave << masterVolume << "\n";
					settingsSave << musicVolume << "\n";
					settingsSave << effectsVolume << "\n";

					settingsSave.close();
				}

				settingsOpen = false;
			}
		}

		// Apply audio settings
		if (audioReady)
		{
			SetMasterVolume(masterVolume);

			for (int i = 0; i < 3; i++)
			{
				SetSoundVolume(levelMusic[i], musicVolume);
			}

			SetSoundVolume(jumpSound, effectsVolume * 0.45f);
			SetSoundVolume(scoreSound, effectsVolume);
			SetSoundVolume(hitSound, effectsVolume);
			SetSoundVolume(unlockSound, effectsVolume * 0.8f);
		}

		// Pause and resume game
		if (gameStarted && !gameOver && !settingsOpen &&
			IsKeyPressed(KEY_P))
		{
			paused = !paused;
		}

		// Start game and level selection
		if (!gameStarted && !settingsOpen)
		{
			if (!levelSelection)
			{
				if (IsKeyPressed(KEY_ENTER) ||
					IsKeyPressed(KEY_SPACE))
				{
					levelSelection = true;
					selectedLevel = 1;
				}
			}
			else
			{
				// Navigate between levels
				if (IsKeyPressed(KEY_RIGHT) && selectedLevel < 3)
				{
					selectedLevel++;
				}

				if (IsKeyPressed(KEY_LEFT) && selectedLevel > 1)
				{
					selectedLevel--;
				}

				// Return to main menu
				if (IsKeyPressed(KEY_BACKSPACE))
				{
					levelSelection = false;
				}

				// Start selected level
				else if ((IsKeyPressed(KEY_ENTER) ||
					IsKeyPressed(KEY_SPACE)) &&
					selectedLevel <= unlockedLevel)
				{
					startingLevel = selectedLevel;
					level = selectedLevel;

					score = 0;
					levelScore = 0;

					gapSize = 220 - level * 20;
					obstacleSpeed = 100 + level * 100;

					levelSelection = false;
					gameStarted = true;
					velocity = jumpForce;

					if (audioReady)
					{
						PlaySound(jumpSound);
					}
				}
			}
		}

		else if (gameStarted && !gameOver && !paused
			&& unlockTimer <= 0.0f && !settingsOpen)
		{
			// Jump
			if (IsKeyPressed(KEY_SPACE))
			{
				velocity = jumpForce;

				if (audioReady)
					PlaySound(jumpSound);
			}

			// Gravity
			velocity += gravity * dt;
			playerY += velocity * dt;

			// Rotation
			rotation += 240 * dt;

			// Update trail
			for (int i = trailLength - 1; i > 0; i--)
			{
				trail[i] = trail[i - 1];
			}

			trail[0] = Vector2{ playerX, playerY };

			// Move obstacle
			obstacleX -= obstacleSpeed * dt;

			// Score system
			if (!obstaclePassed &&
				obstacleX + obstacleWidth < playerX - 30)
			{
				score++;
				obstaclePassed = true;

				// Level progression
				levelScore++;

				if (levelScore >= 10 && level < 3)
				{
					level++;
					levelScore = 0;

					// Update difficulty
					if (level == 2)
					{
						gapSize = 180;
						obstacleSpeed = 300;
					}
					else if (level == 3)
					{
						gapSize = 160;
						obstacleSpeed = 400;
					}

					// Unlock next level permanently
					if (level > unlockedLevel)
					{
						unlockedLevel = level;

						// Activate unlock notification
						newUnlockedLevel = level;
						unlockTimer = 3.0f;

						if (audioReady)
						{
							PlaySound(unlockSound);
						}

						std::ofstream progressSave("progress.txt");

						if (progressSave.is_open())
						{
							progressSave << unlockedLevel;
							progressSave.close();
						}
					}
				}


				if (audioReady)
					PlaySound(scoreSound);

				if (score > highScore)
				{
					highScore = score;

					// Save high score
					std::ofstream outFile("highscore.txt");

					if (outFile.is_open())
					{
						outFile << highScore;
						outFile.close();
					}
				}


				// Increase difficulty
				if (obstacleSpeed < 400)
				{
					obstacleSpeed += 10;
				}
			}

			// Reset obstacle
			if (obstacleX + obstacleWidth < 0)
			{
				obstacleX = 800;
				gapY = GetRandomValue(160, 440);
				obstaclePassed = false;
			}

			// Enemy movement
			if (level == 3)
			{
				enemyX -= enemySpeed * dt;
				enemyRotation += 450 * dt;

				// Respawn enemy
				if (enemyX < -40)
				{
					enemyX = 950;
					enemyY = GetRandomValue(80, 520);
				}

				// Enemy collision
				if (CheckCollisionCircles(
					Vector2{ playerX, playerY }, 30,
					Vector2{ enemyX, enemyY }, enemyRadius))
				{
					gameOver = true;

					if (audioReady)
						PlaySound(hitSound);
				}
			}


			// Bottom limit
			if (playerY > 560)
			{
				playerY = 560;
				velocity = 0;
			}

			// Top limit
			if (playerY < 40)
			{
				playerY = 40;
				velocity = 0;
			}

			// Collision detection
			Rectangle topObstacle = {
				obstacleX, 0, obstacleWidth,
				gapY - gapSize / 2
			};

			Rectangle bottomObstacle = {
				obstacleX, gapY + gapSize / 2,
				obstacleWidth,
				600 - (gapY + gapSize / 2)
			};

			Vector2 player = { playerX, playerY };

			if (CheckCollisionCircleRec(
				player, 30, topObstacle) ||
				CheckCollisionCircleRec(
					player, 30, bottomObstacle))
			{
				gameOver = true;

				if (audioReady)
					PlaySound(hitSound);
			}
		}

		// Restart game or return to menu
		if (!settingsOpen && (gameOver || paused) &&
			(IsKeyPressed(KEY_R) || IsKeyPressed(KEY_M)))
		{
			playerY = 300;
			velocity = 0;
			rotation = 0;

			for (int i = 0; i < trailLength; i++)
			{
				trail[i] = Vector2{ 0, 0 };
			}

			obstacleX = 800;
			gapY = 300;
			obstacleSpeed = 100 + startingLevel * 100;

			enemyX = 950;
			enemyY = 300;
			enemyRotation = 0;

			score = 0;
			levelScore = 0;
			level = startingLevel;
			gapSize = 220 - startingLevel * 20;
			obstaclePassed = false;
			gameOver = false;
			paused = false;
			unlockTimer = 0.0f;

			// Return to main menu
			if (IsKeyPressed(KEY_M))
			{
				gameStarted = false;
			}
		}

		// Start drawing
		BeginDrawing();

		if (level == 1)
		{

			// Night sky
			DrawRectangleGradientV(0, 0, 800, 600,
				Color{ 16, 20, 38, 255 },
				Color{ 80, 51, 77, 255 });

			// Moon
			DrawCircle(620, 120, 65,
				Color{ 247, 223, 181, 255 });

			// Stars
			DrawCircle(90, 80, 2, WHITE);
			DrawCircle(190, 100, 2, WHITE);
			DrawCircle(340, 50, 2, WHITE);
			DrawCircle(470, 130, 2, WHITE);
			DrawCircle(730, 60, 2, WHITE);
			DrawCircle(260, 150, 2, WHITE);

			// Background mountains
			DrawTriangle(
				Vector2{ 0, 500 },
				Vector2{ 150, 200 },
				Vector2{ 350, 500 },
				Color{ 48, 51, 75, 255 });

			DrawTriangle(
				Vector2{ 150, 500 },
				Vector2{ 400, 170 },
				Vector2{ 650, 500 },
				Color{ 48, 51, 75, 255 });

			DrawTriangle(
				Vector2{ 450, 500 },
				Vector2{ 700, 250 },
				Vector2{ 900, 500 },
				Color{ 48, 51, 75, 255 });

			// Mountain snow
			DrawTriangle(
				Vector2{ 325, 269 },
				Vector2{ 400, 170 },
				Vector2{ 475, 269 },
				Color{ 164, 162, 181, 255 });

			// Ground
			DrawRectangle(0, 500, 800, 100,
				Color{ 28, 36, 53, 255 });
		}

		// Level 2 - Bamboo Forest
		else if (level == 2)
		{
			// Green sky
			DrawRectangleGradientV(0, 0, 800, 600,
				Color{ 10, 35, 30, 255 },
				Color{ 65, 110, 75, 255 });

			// Moon
			DrawCircle(620, 100, 55,
				Color{ 210, 235, 180, 255 });

			// Distant bamboo
			for (int x = 10; x < 800; x += 45)
			{
				DrawRectangle(x, 0, 12, 600,
					Color{ 25, 65, 45, 255 });
			}

			// Main bamboo trees
			for (int x = 30; x < 800; x += 110)
			{
				DrawRectangle(x, 0, 22, 600,
					Color{ 35, 100, 55, 255 });

				DrawRectangle(x + 3, 0, 5, 600,
					Color{ 80, 150, 75, 255 });

				// Bamboo joints
				for (int y = 40; y < 600; y += 90)
				{
					DrawRectangle(x - 3, y, 28, 6,
						Color{ 20, 65, 35, 255 });

					// Bamboo leaves
					DrawEllipse(x + 35, y - 15,
						28, 7, DARKGREEN);

					DrawEllipse(x - 15, y + 20,
						25, 7, DARKGREEN);
				}
			}

			// Forest ground
			DrawRectangle(0, 500, 800, 100,
				Color{ 15, 45, 30, 255 });

			// Grass
			for (int x = 0; x < 800; x += 20)
			{
				DrawTriangle(
					Vector2{ (float)x, 510 },
					Vector2{ (float)x + 10, 485 },
					Vector2{ (float)x + 20, 510 },
					DARKGREEN);
			}
		}

		// Level 3 - Ninja Temple
		else if (level == 3)
		{
			// Dark red sky
			DrawRectangleGradientV(0, 0, 800, 600,
				Color{ 20, 10, 25, 255 },
				Color{ 110, 25, 40, 255 });

			// Blood moon glow
			DrawCircle(620, 120, 90,
				Fade(RED, 0.08f));

			DrawCircle(620, 120, 78,
				Fade(RED, 0.15f));

			// Blood moon
			DrawCircle(620, 120, 65,
				Color{ 210, 55, 50, 255 });

			// Background mountains
			DrawTriangle(
				Vector2{ 0, 500 },
				Vector2{ 180, 230 },
				Vector2{ 400, 500 },
				Color{ 40, 20, 35, 255 });

			DrawTriangle(
				Vector2{ 350, 500 },
				Vector2{ 580, 210 },
				Vector2{ 850, 500 },
				Color{ 40, 20, 35, 255 });

			// Japanese temple
			Color temple = { 25, 18, 30, 255 };
			Color roof = { 15, 10, 20, 255 };

			// Temple base
			DrawRectangle(270, 380, 260, 140, temple);

			// Second floor
			DrawRectangle(310, 280, 180, 100, temple);

			// Third floor
			DrawRectangle(350, 200, 100, 80, temple);

			// Bottom roof
			DrawTriangle(
				Vector2{ 220, 390 },
				Vector2{ 400, 320 },
				Vector2{ 580, 390 },
				roof);

			// Middle roof
			DrawTriangle(
				Vector2{ 270, 290 },
				Vector2{ 400, 230 },
				Vector2{ 530, 290 },
				roof);

			// Top roof
			DrawTriangle(
				Vector2{ 315, 210 },
				Vector2{ 400, 140 },
				Vector2{ 485, 210 },
				roof);

			// Golden roof decorations
			DrawRectangle(395, 125, 10, 25, GOLD);
			DrawCircle(400, 125, 7, GOLD);

			// Temple windows
			for (int x = 300; x <= 480; x += 60)
			{
				DrawRectangle(x, 420, 20, 35,
					Color{ 220, 120, 40, 255 });
			}

			DrawRectangle(390, 300, 20, 25,
				Color{ 220, 120, 40, 255 });

			// Ground
			DrawRectangle(0, 500, 800, 100,
				Color{ 20, 15, 25, 255 });

			// Ground mist
			DrawRectangleGradientV(0, 460, 800, 140,
				Fade(RED, 0.0f),
				Fade(RED, 0.12f));
		}


		// Draw trail particles
		for (int i = trailLength - 1; i > 0; i--)
		{
			if (trail[i].x == 0)
			{
				continue;
			}

			float alpha =
				1.0f - (float)i / trailLength;

			float size = 10.0f * alpha;

			DrawCircleV(
				Vector2{
					trail[i].x - i * 5.0f,
					trail[i].y
				},
				size,
				Fade(SKYBLUE, alpha * 0.5f)
			);
		}

		// Metallic shuriken
		for (int i = 0; i < 4; i++)
		{
			float angle =
				(rotation + i * 90) * DEG2RAD;

			Vector2 tip = {
				playerX + cosf(angle) * 35,
				playerY + sinf(angle) * 35
			};

			Vector2 left = {
				playerX + cosf(angle - 1.2f) * 15,
				playerY + sinf(angle - 1.2f) * 15
			};

			Vector2 right = {
				playerX + cosf(angle + 1.2f) * 15,
				playerY + sinf(angle + 1.2f) * 15
			};

			Vector2 center = {
				playerX,
				playerY
			};

			// Bright metallic side
			DrawTriangle(tip, left, center,
				Color{ 220, 230, 240, 255 });

			// Dark metallic side
			DrawTriangle(tip, center, right,
				Color{ 105, 120, 140, 255 });

			// Sharp blade edges
			DrawLineEx(tip, left, 1.5f, WHITE);
			DrawLineEx(tip, right, 1.0f, DARKGRAY);
		}

		// Metallic center
		DrawCircle(playerX, playerY, 13, DARKGRAY);

		DrawCircle(playerX, playerY, 11,
			Color{ 170, 185, 200, 255 });

		DrawCircleLines(playerX, playerY, 11, WHITE);

		// Center hole
		DrawCircle(playerX, playerY, 5, BLACK);
		DrawCircleLines(playerX, playerY, 6, LIGHTGRAY);

		// Draw enemy shuriken
		if (level == 3)
		{
			DrawCircle(enemyX, enemyY, 30,
				Fade(RED, 0.15f));

			for (int i = 0; i < 4; i++)
			{
				float angle =
					(enemyRotation + i * 90) * DEG2RAD;

				Vector2 tip = {
					enemyX + cosf(angle) * 25,
					enemyY + sinf(angle) * 25
				};

				Vector2 left = {
					enemyX + cosf(angle - 1.2f) * 10,
					enemyY + sinf(angle - 1.2f) * 10
				};

				Vector2 right = {
					enemyX + cosf(angle + 1.2f) * 10,
					enemyY + sinf(angle + 1.2f) * 10
				};

				Vector2 center = { enemyX, enemyY };

				DrawTriangle(tip, left, center, RED);
				DrawTriangle(tip, center, right, MAROON);
				DrawLineEx(tip, left, 1.5f, ORANGE);
			}

			DrawCircle(enemyX, enemyY, 9, MAROON);
			DrawCircleLines(enemyX, enemyY, 9, RED);
			DrawCircle(enemyX, enemyY, 4, BLACK);
		}


		// Japanese wooden obstacles
		float topHeight = gapY - gapSize / 2;
		float bottomY = gapY + gapSize / 2;

		// Wood colors
		Color wood = { 89, 48, 46, 255 };
		Color border = { 163, 75, 64, 255 };
		Color darkWood = { 56, 32, 34, 255 };
		Color gold = { 212, 163, 78, 255 };

		// Obstacle colors by level
		if (level == 2)
		{
			wood = Color{ 45, 110, 50, 255 };
			border = Color{ 100, 165, 65, 255 };
			darkWood = Color{ 20, 65, 30, 255 };
			gold = Color{ 180, 210, 90, 255 };
		}
		else if (level == 3)
		{
			wood = Color{ 45, 40, 50, 255 };
			border = Color{ 150, 35, 45, 255 };
			darkWood = Color{ 20, 15, 25, 255 };
			gold = Color{ 230, 180, 60, 255 };
		}


		// Top obstacle
		DrawRectangle(obstacleX, 0,
			obstacleWidth, topHeight, wood);

		// Bottom obstacle
		DrawRectangle(obstacleX, bottomY,
			obstacleWidth, 600 - bottomY, wood);

		// Red wooden borders
		DrawRectangle(obstacleX + 5, 0,
			8, topHeight, border);

		DrawRectangle(obstacleX + obstacleWidth - 13,
			0, 8, topHeight, border);

		DrawRectangle(obstacleX + 5, bottomY,
			8, 600 - bottomY, border);

		DrawRectangle(obstacleX + obstacleWidth - 13,
			bottomY, 8, 600 - bottomY, border);

		// Wood details
		for (int i = 25;
			i < obstacleWidth - 15; i += 20)
		{
			DrawRectangle(obstacleX + i, 0,
				2, topHeight, darkWood);

			DrawRectangle(obstacleX + i, bottomY,
				2, 600 - bottomY, darkWood);
		}

		// Red edges
		DrawRectangle(obstacleX, topHeight - 18,
			obstacleWidth, 18, border);

		DrawRectangle(obstacleX, bottomY,
			obstacleWidth, 18, border);

		// Golden details
		DrawRectangle(obstacleX, topHeight - 5,
			obstacleWidth, 4, gold);

		DrawRectangle(obstacleX, bottomY + 1,
			obstacleWidth, 4, gold);
		// Bamboo obstacle details
		if (level == 2)
		{
			for (int y = 30; y < topHeight - 10; y += 45)
			{
				DrawRectangle(obstacleX, y,
					obstacleWidth, 5, darkWood);
			}
		}

		// Bamboo obstacle details
		if (level == 2)
		{
			for (int y = 30; y < topHeight - 10; y += 45)
			{
				DrawRectangle(obstacleX, y,
					obstacleWidth, 5, darkWood);
			}

			for (int y = bottomY + 30; y < 600; y += 45)
			{
				DrawRectangle(obstacleX, y,
					obstacleWidth, 5, darkWood);
			}
		}


		// Game interface
		DrawText("SHURIKEN RUSH",
			20, 20, 30, WHITE);

		DrawText("SPACE: Jump | P: Pause",
			20, 60, 20, LIGHTGRAY);

		// Display current level
		DrawText(TextFormat("LEVEL %i", level),
			20, 90, 25, GOLD);

		// Level progress
		if (level < 3)
		{
			DrawText(TextFormat("Progress: %i/10", levelScore),
				20, 120, 18, LIGHTGRAY);

			DrawRectangle(20, 145, 150, 8, DARKGRAY);

			DrawRectangle(20, 145,
				levelScore * 15, 8, GOLD);
		}
		else
		{
			DrawText("FINAL LEVEL",
				20, 120, 18, GOLD);
		}

		// Display score
		DrawText(TextFormat("%i", score),
			380, 30, 50, GOLD);

		DrawText(TextFormat("BEST: %i", highScore),
			620, 20, 25, WHITE);

		// Level unlocked notification
		if (unlockTimer > 0.0f && gameStarted && !gameOver)
		{
			// Fade animation
			float alpha = fminf(1.0f,
				fminf((3.0f - unlockTimer) * 4.0f,
					unlockTimer * 4.0f));

			// Notification panel
			Rectangle unlockPanel = { 175, 165, 450, 250 };

			DrawRectangleRounded(unlockPanel,
				0.08f, 12,
				Fade(Color{ 20, 21, 34, 255 }, alpha));

			DrawRectangleLinesEx(unlockPanel,
				3, Fade(GOLD, alpha));

			// Animated stars
			for (int i = 0; i < 8; i++)
			{
				float angle =
					(menuRotation + i * 45) * DEG2RAD;

				float x = 400 + cosf(angle) * 45;
				float y = 215 + sinf(angle) * 25;

				DrawCircle(x, y, 3,
					Fade(GOLD, alpha));
			}

			// Unlocked lock icon
			DrawRectangleRounded(
				Rectangle{ 385, 210, 30, 25 },
				0.2f, 8, Fade(GOLD, alpha));

			DrawRing(Vector2{ 400, 210 },
				10, 14, 180, 360, 20,
				Fade(GOLD, alpha));

			DrawCircle(400, 220, 4,
				Fade(BLACK, alpha));

			// Main title
			DrawText("LEVEL UNLOCKED!",
				400 - MeasureText("LEVEL UNLOCKED!", 32) / 2,
				255, 32, Fade(GOLD, alpha));

			// Level number
			const char* unlockedText =
				TextFormat("LEVEL %i", newUnlockedLevel);

			DrawText(unlockedText,
				400 - MeasureText(unlockedText, 28) / 2,
				305, 28, Fade(WHITE, alpha));

			// Level name
			const char* unlockedName =
				newUnlockedLevel == 2 ?
				"BAMBOO FOREST" : "NINJA TEMPLE";

			DrawText(unlockedName,
				400 - MeasureText(unlockedName, 23) / 2,
				345, 23, Fade(
					newUnlockedLevel == 2 ? GREEN : RED,
					alpha));

			DrawText("New challenge unlocked!",
				400 - MeasureText(
					"New challenge unlocked!", 17) / 2,
				380, 17, Fade(LIGHTGRAY, alpha));
		}


		// Pause screen
		if (paused && !gameOver)
		{
			// Dark overlay
			DrawRectangle(0, 0, 800, 600,
				Fade(BLACK, 0.7f));

			// Pause panel
			Rectangle pausePanel = { 210, 140, 380, 360 };

			DrawRectangleRounded(pausePanel, 0.08f, 12,
				Color{ 20, 21, 34, 255 });

			DrawRectangleLinesEx(pausePanel, 2, GOLD);

			// Pause icon
			DrawRectangle(380, 165, 13, 32, GOLD);
			DrawRectangle(407, 165, 13, 32, GOLD);

			// Title
			DrawText("PAUSED",
				400 - MeasureText("PAUSED", 42) / 2,
				215, 42, WHITE);

			// Resume button
			Rectangle resumeButton = { 250, 275, 300, 48 };

			DrawRectangleRounded(resumeButton,
				0.2f, 8, MAROON);

			DrawRectangleLinesEx(resumeButton, 2, GOLD);

			DrawText("P - RESUME",
				400 - MeasureText("P - RESUME", 23) / 2,
				287, 23, GOLD);

			// Restart option
			DrawText("R - RESTART",
				400 - MeasureText("R - RESTART", 22) / 2,
				350, 22, LIGHTGRAY);

			// Main menu option
			DrawText("M - MAIN MENU",
				400 - MeasureText("M - MAIN MENU", 22) / 2,
				400, 22, LIGHTGRAY);

			// Settings option
			DrawText("O - SETTINGS",
				400 - MeasureText("O - SETTINGS", 22) / 2,
				450, 22, GOLD);
		}


		// Game Over screen
		if (gameOver)
		{
			// Dark overlay
			DrawRectangle(0, 0, 800, 600,
				Fade(BLACK, 0.7f));

			// Main panel
			Rectangle panel = { 175, 100, 450, 400 };

			DrawRectangleRounded(panel, 0.08f, 12,
				Color{ 20, 21, 34, 255 });

			DrawRectangleLinesEx(panel, 2, GOLD);

			// Game Over title
			DrawText("GAME OVER",
				400 - MeasureText("GAME OVER", 46) / 2,
				120, 46, RED);

			// Subtitle
			DrawText("YOUR NINJA JOURNEY HAS ENDED",
				400 - MeasureText(
					"YOUR NINJA JOURNEY HAS ENDED", 16) / 2,
				180, 16, LIGHTGRAY);

			DrawLine(220, 215, 580, 215, GOLD);

			// Final score
			DrawText("SCORE", 255, 235, 20, LIGHTGRAY);

			DrawText(TextFormat("%i", score),
				290 - MeasureText(
					TextFormat("%i", score), 46) / 2,
				260, 46, WHITE);

			// Best score
			DrawText("BEST", 485, 235, 20, LIGHTGRAY);

			DrawText(TextFormat("%i", highScore),
				510 - MeasureText(
					TextFormat("%i", highScore), 46) / 2,
				260, 46, GOLD);

			// Level reached
			const char* levelText =
				TextFormat("LEVEL REACHED: %i", level);

			DrawText(levelText,
				400 - MeasureText(levelText, 22) / 2,
				325, 22, LIGHTGRAY);

			// Retry button
			Rectangle retryButton = { 235, 365, 330, 50 };

			DrawRectangleRounded(retryButton,
				0.2f, 8, MAROON);

			DrawRectangleLinesEx(retryButton, 2, GOLD);

			DrawText("PRESS R TO RETRY",
				400 - MeasureText("PRESS R TO RETRY", 23) / 2,
				378, 23, GOLD);

			// Return to menu
			DrawText("PRESS M FOR MAIN MENU",
				400 - MeasureText(
					"PRESS M FOR MAIN MENU", 19) / 2,
				445, 19, LIGHTGRAY);
		}

		// Main menu
		if (!gameStarted && !levelSelection)
		{
			// Background
			DrawRectangleGradientV(0, 0, 800, 600,
				Color{ 16, 20, 38, 255 },
				Color{ 80, 30, 50, 255 });

			// Red moon glow
			DrawCircle(400, 175, 115, Fade(RED, 0.08f));
			DrawCircle(400, 175, 100, Fade(RED, 0.13f));

			// Red moon
			DrawCircle(400, 175, 85,
				Color{ 190, 55, 55, 255 });

			// Mountains
			DrawTriangle(
				Vector2{ 0, 500 },
				Vector2{ 160, 270 },
				Vector2{ 350, 500 },
				Color{ 35, 29, 48, 255 });

			DrawTriangle(
				Vector2{ 400, 500 },
				Vector2{ 650, 250 },
				Vector2{ 850, 500 },
				Color{ 35, 29, 48, 255 });

			// Ground
			DrawRectangle(0, 500, 800, 100,
				Color{ 20, 18, 30, 255 });

			// Animated shuriken
			for (int i = 0; i < 4; i++)
			{
				float angle =
					(menuRotation + i * 90) * DEG2RAD;

				Vector2 tip = {
					400 + cosf(angle) * 65,
					175 + sinf(angle) * 65
				};

				Vector2 left = {
					400 + cosf(angle - 1.2f) * 25,
					175 + sinf(angle - 1.2f) * 25
				};

				Vector2 right = {
					400 + cosf(angle + 1.2f) * 25,
					175 + sinf(angle + 1.2f) * 25
				};

				Vector2 center = { 400, 175 };

				DrawTriangle(tip, left, center,
					Color{ 220, 230, 240, 255 });

				DrawTriangle(tip, center, right,
					Color{ 105, 120, 140, 255 });

				DrawLineEx(tip, left, 2, WHITE);
			}

			DrawCircle(400, 175, 19, LIGHTGRAY);
			DrawCircleLines(400, 175, 19, WHITE);
			DrawCircle(400, 175, 8, BLACK);

			// Game title
			int titleWidth = MeasureText("SHURIKEN RUSH", 55);

			DrawText("SHURIKEN RUSH",
				403 - titleWidth / 2, 275, 55, BLACK);

			DrawText("SHURIKEN RUSH",
				400 - titleWidth / 2, 272, 55, WHITE);

			// Subtitle
			DrawText("THE NINJA CHALLENGE",
				400 - MeasureText("THE NINJA CHALLENGE", 22) / 2,
				335, 22, GOLD);

			// Start button
			Rectangle startButton = { 250, 385, 300, 60 };

			DrawRectangleRounded(startButton,
				0.2f, 8, MAROON);

			DrawRectangleLinesEx(startButton, 2, GOLD);

			DrawText("PRESS ENTER",
				400 - MeasureText("PRESS ENTER", 28) / 2,
				401, 28, GOLD);

			// Controls
			DrawText("O - SETTINGS",
				400 - MeasureText("O - SETTINGS", 23) / 2,
				465, 23, GOLD);

			// Saved high score
			const char* bestText =
				TextFormat("BEST SCORE: %i", highScore);

			DrawText(bestText,
				400 - MeasureText(bestText, 20) / 2,
				502, 20, GOLD);

			// Version
			// Creator credits
			DrawLine(240, 536, 560, 536,
				Fade(GOLD, 0.5f));

			DrawText("CREATED & DEVELOPED BY",
				400 - MeasureText("CREATED & DEVELOPED BY", 12) / 2,
				540, 12, LIGHTGRAY);

			DrawText("Anthony Villamediana",
				400 - MeasureText("Anthony Villamediana", 23) / 2,
				557, 23, GOLD);

			// Game version
			DrawText("V1.0", 715, 575, 12, GRAY);
		}

		// Level selection screen
		if (!gameStarted && levelSelection)
		{
			// Background
			DrawRectangleGradientV(0, 0, 800, 600,
				Color{ 16, 20, 38, 255 },
				Color{ 80, 30, 50, 255 });

			// Title
			DrawText("SELECT LEVEL",
				400 - MeasureText("SELECT LEVEL", 44) / 2,
				45, 44, WHITE);

			DrawText("CHOOSE YOUR CHALLENGE",
				400 - MeasureText(
					"CHOOSE YOUR CHALLENGE", 20) / 2,
				105, 20, GOLD);

			// Level names
			const char* levelNames[] = {
				"Night Mountains",
				"Bamboo Forest",
				"Ninja Temple"
			};

			// Draw the three level cards
			for (int i = 1; i <= 3; i++)
			{
				int x = 55 + (i - 1) * 240;
				bool unlocked = i <= unlockedLevel;

				Rectangle card = {
					(float)x, 170, 210, 285
				};

				DrawRectangleRounded(card, 0.08f, 10,
					Color{ 20, 21, 34, 255 });

				DrawRectangleLinesEx(card,
					selectedLevel == i ? 3 : 1,
					selectedLevel == i ? GOLD : GRAY);

				// Level 1 preview
				if (i == 1)
				{
					DrawRectangle(x + 10, 180, 190, 130,
						Color{ 40, 45, 70, 255 });

					DrawCircle(x + 155, 210, 22,
						Color{ 247, 223, 181, 255 });

					DrawTriangle(
						Vector2{ (float)x + 10, 310 },
						Vector2{ (float)x + 110, 310 },
						Vector2{ (float)x + 65, 215 },
						GRAY);

					DrawTriangle(
						Vector2{ (float)x + 80, 310 },
						Vector2{ (float)x + 200, 310 },
						Vector2{ (float)x + 155, 240 },
						DARKGRAY);
				}

				// Level 2 preview
				else if (i == 2)
				{
					DrawRectangle(x + 10, 180, 190, 130,
						Color{ 20, 60, 40, 255 });

					DrawCircle(x + 155, 210, 22,
						Color{ 180, 210, 150, 255 });

					for (int b = 0; b < 5; b++)
					{
						int bambooX = x + 25 + b * 35;

						DrawRectangle(bambooX, 180,
							10, 130, DARKGREEN);

						for (int j = 0; j < 4; j++)
						{
							DrawRectangle(bambooX - 2,
								190 + j * 30,
								14, 4, GREEN);
						}
					}
				}

				// Level 3 preview
				else if (i == 3)
				{
					DrawRectangle(x + 10, 180, 190, 130,
						Color{ 80, 25, 40, 255 });

					DrawCircle(x + 155, 210, 25, RED);

					DrawRectangle(x + 65, 250,
						80, 60, BLACK);

					DrawTriangle(
						Vector2{ (float)x + 40, 255 },
						Vector2{ (float)x + 170, 255 },
						Vector2{ (float)x + 105, 215 },
						BLACK);

					DrawRectangle(x + 80, 220,
						50, 30, BLACK);

					DrawTriangle(
						Vector2{ (float)x + 65, 225 },
						Vector2{ (float)x + 145, 225 },
						Vector2{ (float)x + 105, 190 },
						BLACK);

					DrawRectangle(x + 95, 275,
						20, 35, MAROON);
				}

				// Darken locked levels
				if (!unlocked)
				{
					DrawRectangle(x + 10, 180,
						190, 130, Fade(BLACK, 0.5f));
				}

				// Level number
				const char* numberText =
					TextFormat("LEVEL %i", i);

				DrawText(numberText,
					x + 105 - MeasureText(numberText, 25) / 2,
					325, 25, WHITE);

				// Level name
				DrawText(levelNames[i - 1],
					x + 105 -
					MeasureText(levelNames[i - 1], 16) / 2,
					365, 16, LIGHTGRAY);

				// Unlocked status
				if (unlocked)
				{
					DrawText("UNLOCKED",
						x + 105 -
						MeasureText("UNLOCKED", 18) / 2,
						415, 18, GREEN);
				}
				else
				{
					// Lock icon
					DrawCircle(x + 105, 400, 9, GRAY);
					DrawCircle(x + 105, 400, 5,
						Color{ 20, 21, 34, 255 });

					DrawRectangle(x + 93, 400,
						24, 17, GRAY);

					DrawCircle(x + 105, 407, 3, BLACK);

					DrawText("LOCKED",
						x + 105 -
						MeasureText("LOCKED", 16) / 2,
						430, 16, GRAY);
				}
			}

			// Navigation instructions
			DrawText("LEFT / RIGHT - SELECT",
				400 - MeasureText(
					"LEFT / RIGHT - SELECT", 20) / 2,
				485, 20, GOLD);

			if (selectedLevel <= unlockedLevel)
			{
				DrawText("ENTER - PLAY",
					400 - MeasureText("ENTER - PLAY", 20) / 2,
					520, 20, WHITE);
			}
			else
			{
				const char* requirement = TextFormat(
					"Score 10 points in Level %i",
					selectedLevel - 1);

				DrawText(requirement,
					400 - MeasureText(requirement, 18) / 2,
					520, 18, RED);
			}

			DrawText("BACKSPACE - MAIN MENU",
				400 - MeasureText(
					"BACKSPACE - MAIN MENU", 18) / 2,
				560, 18, LIGHTGRAY);
		}

		// Settings screen
		if (settingsOpen)
		{
			// Background
			DrawRectangleGradientV(0, 0, 800, 600,
				Color{ 16, 20, 38, 255 },
				Color{ 80, 30, 50, 255 });

			// Main panel
			Rectangle settingsPanel = { 120, 35, 560, 530 };

			DrawRectangleRounded(settingsPanel,
				0.08f, 12, Color{ 20, 21, 34, 255 });

			DrawRectangleLinesEx(settingsPanel, 2, GOLD);

			// Title
			DrawText("SETTINGS",
				400 - MeasureText("SETTINGS", 45) / 2,
				65, 45, GOLD);

			DrawText("AUDIO CONFIGURATION",
				400 - MeasureText(
					"AUDIO CONFIGURATION", 18) / 2,
				120, 18, LIGHTGRAY);

			DrawLine(165, 150, 635, 150, GOLD);

			const char* settingNames[] = {
				"MASTER VOLUME",
				"MUSIC VOLUME",
				"SOUND EFFECTS"
			};

			float volumes[] = {
				masterVolume,
				musicVolume,
				effectsVolume
			};

			// Volume controls
			for (int i = 0; i < 3; i++)
			{
				int y = 180 + i * 90;

				Color selectedColor =
					selectedSetting == i ? GOLD : LIGHTGRAY;

				// Selection arrow
				if (selectedSetting == i)
				{
					DrawTriangle(
						Vector2{ 150, (float)y },
						Vector2{ 150, (float)y + 20 },
						Vector2{ 165, (float)y + 10 },
						GOLD);
				}

				// Volume name
				DrawText(settingNames[i],
					180, y, 23, selectedColor);

				// Percentage
				DrawText(TextFormat("%i%%",
					(int)roundf(volumes[i] * 100)),
					565, y, 23, selectedColor);

				// Empty volume bar
				Rectangle bar = {
					180, (float)y + 35, 440, 18
				};

				DrawRectangleRounded(bar,
					0.5f, 8, DARKGRAY);

				// Filled volume bar
				if (volumes[i] > 0.0f)
				{
					Rectangle filledBar = {
						180, (float)y + 35,
						440 * volumes[i], 18
					};

					DrawRectangleRounded(filledBar,
						0.5f, 8, selectedColor);
				}

				// Slider handle
				DrawCircle(
					180 + 440 * volumes[i],
					y + 44, 12, selectedColor);

				DrawCircleLines(
					180 + 440 * volumes[i],
					y + 44, 12, WHITE);
			}

			// Reset defaults
			DrawText("D - RESET DEFAULTS",
				400 - MeasureText(
					"D - RESET DEFAULTS", 18) / 2,
				445, 18, LIGHTGRAY);

			// Save and return button
			Rectangle backButton = { 200, 480, 400, 42 };

			DrawRectangleRounded(backButton,
				0.2f, 8, MAROON);

			DrawRectangleLinesEx(backButton, 2, GOLD);

			DrawText("BACKSPACE - SAVE & RETURN",
				400 - MeasureText(
					"BACKSPACE - SAVE & RETURN", 19) / 2,
				492, 19, GOLD);

			// Instructions
			DrawText("UP / DOWN: Select | LEFT / RIGHT: Adjust",
				400 - MeasureText(
					"UP / DOWN: Select | LEFT / RIGHT: Adjust",
					15) / 2,
				535, 15, LIGHTGRAY);
		}

		EndDrawing();

		SwapScreenBuffer();
		PollInputEvents();
		WaitTime(1.0 / 60.0);
	}

	// Release audio resources
	if (audioReady)
	{
		UnloadSound(jumpSound);
		UnloadSound(scoreSound);
		UnloadSound(hitSound);
		for (int i = 0; i < 3; i++)
		{
			UnloadSound(levelMusic[i]);
		}
		UnloadSound(unlockSound);

		CloseAudioDevice();
	}

	CloseWindow();

	return 0;
}
