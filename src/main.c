// Matthew Heltman 
// Oct 11 2026
//
// An app for randomized character generations 

#include <string.h>

#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

bool UserProvidedNameBTNPressed;
bool RandomNameBtnPressed;
bool SaveBTNPressed;
bool RetryBTNPressed;
bool ShowNameInput; 
bool RandomizeName; 
bool editName; 
bool nameConfirmed; 

int randomName; 

char name[100]; 

char vitality[20]; 
char strength[20]; 
char agility[20];
char charisma[20]; 
char intelligence[24]; 
char wisdom[20];

int vit; 
int str;
int agi;
int cha;
int intel; 
int wis; 


void resetVariables() {
	UserProvidedNameBTNPressed = false;
	RandomNameBtnPressed = false;
	SaveBTNPressed = false;
	RetryBTNPressed = false;	
	ShowNameInput = false; 
	RandomizeName = false; 
	editName = false; 
	nameConfirmed = false; 
	
	randomName = GetRandomValue(1, 19947); 

	strcpy(name, ""); 

	vit = GetRandomValue(8, 16); 
	str = GetRandomValue(8, 16); 
	agi = GetRandomValue(8, 16); 
	cha = GetRandomValue(8, 16); 
	intel = GetRandomValue(8, 16); 
	wis = GetRandomValue(8, 16);
	
	snprintf(vitality, sizeof(vitality), "Vitality: %d", vit);
    snprintf(strength, sizeof(strength), "Strength: %d", str);
	snprintf(agility, sizeof(agility), "Agility: %d", agi);
	snprintf(charisma, sizeof(charisma), "Charisma: %d", cha);
	snprintf(intelligence, sizeof(intelligence), "Intelligence: %d", intel);
	snprintf(wisdom, sizeof(wisdom), "Wisdom: %d", wis);

}


int main () {

	InitWindow(700, 500, "Character Gen"); 
	SetTargetFPS(60); 

    resetVariables(); 


	char greet[128]; 

	char buffer[100]; 
	
	while (!WindowShouldClose()) {

		// Update Logic 
		if (UserProvidedNameBTNPressed) {
			ShowNameInput = true; 
			
		}

		if (RandomNameBtnPressed) {
			RandomizeName = true; 
		}

		BeginDrawing(); 

            ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR))); 

            // raygui: controls drawing
            //----------------------------------------------------------------------------------
            GuiLabel((Rectangle){ 48, 20, 400, 40 }, "Welcome Adventurer! Would you like to provide a name or be given a name?");

			if (ShowNameInput) {
				GuiDisable(); 
				RandomNameBtnPressed = GuiButton((Rectangle){ 224, 50, 120, 24 }, "Give me a Name"); 
				GuiEnable(); 

				GuiLabel((Rectangle){48, 90, 200, 24}, "Please enter your name: ");
				if (GuiTextBox((Rectangle){224, 90, 200, 24}, name, sizeof(name), editName)) {
					editName = !editName; 
				} 

				if (GuiButton((Rectangle){48, 120, 120, 24}, "Confirm")) {
					strcpy(greet, "Hello, "); 
					editName = false; 
					nameConfirmed = true; 

					strcat(greet, name); 
				}
			} else {
				RandomNameBtnPressed = GuiButton((Rectangle){ 224, 50, 120, 24 }, "Give me a Name"); 
			}

			if (RandomizeName) {
				GuiDisable(); 
				UserProvidedNameBTNPressed = GuiButton((Rectangle){ 48, 50, 120, 24 }, "Own Name"); 
				GuiEnable(); 

				FILE *readFilePtr = fopen("./names.txt", "r"); 

				if (readFilePtr == NULL) {
					printf("failed to open names.txt"); 

					return 1; 
				}

				for (int i = 0 ; i < randomName+1; i ++ ){
					
					fgets(buffer, sizeof(buffer), readFilePtr); 

					if (i == randomName) {
						strcpy(name, buffer); 
					}
				}

				fclose(readFilePtr); 

				strcpy(greet, "Hello, "); 
				nameConfirmed = true;

				strcat(greet, name); 
			} else {
				UserProvidedNameBTNPressed = GuiButton((Rectangle){ 48, 50, 120, 24 }, "Own Name"); 
			}


			if (nameConfirmed) {
	            GuiLabel((Rectangle){ 48, 150, 120, 24 }, greet);
    	        GuiLabel((Rectangle){ 48, 180, 168, 24 }, "Here are your current stats: ");
        	    GuiLabel((Rectangle){ 48, 210, 120, 24 }, vitality);
	            GuiLabel((Rectangle){ 48, 240, 120, 24 }, strength);
    	        GuiLabel((Rectangle){ 48, 270, 120, 24 }, agility);
        	    GuiLabel((Rectangle){ 48, 300, 120, 24 }, charisma);
	            GuiLabel((Rectangle){ 48, 330, 120, 24 }, intelligence);
    		    GuiLabel((Rectangle){ 48, 360, 120, 24 }, wisdom);
            	GuiLabel((Rectangle){ 48, 390, 504, 32 }, "Would you like to Save this information to parchment? Or would you like to retry this process? ");
            	SaveBTNPressed = GuiButton((Rectangle){ 48, 420, 120, 24 }, "Save"); 
            	RetryBTNPressed = GuiButton((Rectangle){ 224, 420, 120, 24 }, "Retry"); 
			}
			
			if (SaveBTNPressed) {
				
				name[strcspn(name, "\n")] = '\0';

				char outFileName[100]; 
				snprintf(outFileName, sizeof(outFileName), "Characters/%s.txt", name); 

				FILE *writeFilePtr = fopen(outFileName, "w"); 

				fprintf(writeFilePtr, "Name: %s\n", name); 
				fprintf(writeFilePtr, "%s\n", vitality); 
				fprintf(writeFilePtr, "%s\n", strength);
				fprintf(writeFilePtr, "%s\n", agility);
				fprintf(writeFilePtr, "%s\n", charisma);
				fprintf(writeFilePtr, "%s\n", intelligence);
				fprintf(writeFilePtr, "%s\n", wisdom);

				fclose(writeFilePtr); 
			}

			if (RetryBTNPressed) {
				resetVariables(); 
			}

		EndDrawing();
	}

	CloseWindow(); 

	return 0; 

}
