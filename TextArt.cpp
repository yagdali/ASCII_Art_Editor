/*
* This program allows display and editing of text art (also called ASCII art).
*/

#include <iostream>
#include <fstream>
#include <cctype>
#include <windows.h>
#include <conio.h>
using namespace std;

const int BUFFERSIZE = 20;
const int FILENAMESIZE = 255;
const int MAXROWS = 22;
const int MAXCOLS = 80;


// ASCII codes for special keys; for editing
const char ESC = 27;
const char LEFTARROW = 75;
const char UPARROW = 72;
const char RIGHTARROW = 77;
const char DOWNARROW = 80;
const char SPECIAL = (char)224;



/*
* Gets a filename from the user. If file can be opened for reading,
* this function loads the file's contents into canvas.
* File is a TXT file located in the SavedFiles folder.
* If file cannot be opened, error message is displayed and
* canvas is left unchanged.
*/
void loadCanvas(char canvas[][MAXCOLS]);

/*
* Gets a filename from the user. If file can be opened for writing,
* this function writes the canvas contents into the file.
* File is a TXT file located in the SavedFiles folder.
* If file cannot be opened, error message is displayed.
*/
void saveCanvas(char canvas[][MAXCOLS]);

/*
* Initializes canvas to contain all spaces.
*/
void initCanvas(char canvas[][MAXCOLS]);

/*
* Displays canvas contents on the screen, with a border
* around the right and bottom edges.
*/
void displayCanvas(char canvas[][MAXCOLS]);

/*
* Allows user to edit the canvas by moving the cursor around and
* entering characters. Editing continues until the ESC key is pressed.
*/
void editCanvas(char canvas[][MAXCOLS]);

/*
* Copies contents of the "from" canvas into the "to" canvas.
*/
void copyCanvas(char to[][MAXCOLS], char from[][MAXCOLS]);

/*
* Replaces all instances of a character in the canvas.
* oldCh is the character to be replaced.
* newCh character is the character to replace with.
*/
void replace(char canvas[][MAXCOLS], char oldCh, char newCh);

/*
* Shifts contents of the canvas by a specified number of rows and columns.
* rowValue is the number of rows by which to shift
*    positive numbers shift downward; negative numbers shift upward
* colValue is the number of rows by which to shift
*    positive numbers shift right; negative numbers shift left
*/
void moveCanvas(char canvas[][MAXCOLS], int rowValue, int colValue);

/*
* Clears a line on the output screen, then resets the cursor back to the
* beginning of this line.
* lineNum is the line number on the output screen to clear
* numOfChars is the number of characters to clear on this line
*/
void clearLine(int lineNum, int numOfChars);

/*
* Moves the cursor in the output window to a specified row and column.
* The next output produced by the program will begin at this position.
*/
void gotoxy(short row, short col);


int main()
{
	char canvas[MAXROWS][MAXCOLS];
	char input;
	char menu[] = "<E>dit / <M>ove / <R>eplace / <U>ndo / <L>oad / <S>ave / <Q>uit: ";
	int menuLength = strlen(menu) + 10;
	char backUp[MAXROWS][MAXCOLS];
	initCanvas(backUp);
	system("cls");
	initCanvas(canvas);

	do
	{
		displayCanvas(canvas);
		printf("%s", menu);
		cin >> input;
		cin.ignore();
		input = toupper(input);

		clearLine(MAXROWS + 1, menuLength);

		switch (input) {
		case 'E':
			printf("Press <ESC> to stop editing");
			copyCanvas(backUp, canvas);
			editCanvas(canvas);
			break;

		case 'M':
			int rowValue;
			int colValue;
			cout << "Enter column units to move: ";
			cin >> colValue;
			cout << "Enter row units to move: ";
			cin >> rowValue;
			copyCanvas(backUp, canvas);
			moveCanvas(canvas, rowValue, colValue);
			break;

		case 'R':

			char oldCh[2];
			char newCh[2];
			cout <<"Enter character to replace: ";
			cin.getline(oldCh, 2);
			cout << "Enter character to replace with: ";
			cin.getline(newCh, 2);
			copyCanvas(backUp, canvas);
			replace(canvas, oldCh[0], newCh[0]);
			break;

		case 'U':
			copyCanvas(canvas, backUp);
			break;

		case 'L':
			copyCanvas(backUp, canvas);
			loadCanvas(canvas);
			break;

		case 'S':
			saveCanvas(canvas);
			break;

		}
		clearLine(MAXROWS + 2, menuLength);
		clearLine(MAXROWS + 3, menuLength);

	} while (input != 'Q');

	return 0;
}


void gotoxy(short row, short col)
{
	//Allows user to move cursor into a specific row and column.
	COORD pos = { col, row };
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}


void clearLine(int lineNum, int numOfChars)
{
	// Move cursor to the beginning of the specified line on the console
	gotoxy(lineNum, 0);

	// Write a specified number of spaces to overwrite characters
	for (int x = 0; x < numOfChars; x++)
		cout << " ";

	// Move cursor back to the beginning of the line
	gotoxy(lineNum, 0);
}


void replace(char canvas[][MAXCOLS], char oldCh, char newCh)
{
	// Replaces all characters in the canvas
	for (int x = 0; x < MAXROWS; x++)
	{
		for (int y = 0; y < MAXCOLS; y++)
		{
			if (canvas[x][y] == oldCh)
			{
				canvas[x][y] = newCh;
			}
		}
	}
}


void editCanvas(char canvas[][MAXCOLS])
{
	char input;
	int row = 0, col = 0;

	// Move cursor to row,col and then get
	// a single character from the keyboard
	gotoxy(row, col);
	input = _getch();

	// keeps function running until user
	// decides to finish by using ESC key
	while (input != ESC) {

		// keys used for navigating the canvas
		if (input == SPECIAL) {

			// lets user continually use arrow keys instead of
			// having to reenter the loop
			input = _getch();

			if (input == LEFTARROW) {
				if (col > 0) {
					col = col - 1;
				}
			}
			else if (input == RIGHTARROW) {
				if (col < MAXCOLS - 1) {
					col = col + 1;
				}
			}
			else if (input == UPARROW) {
				if (row > 0) {
					row = row - 1;
				}
			}
			else if (input == DOWNARROW) {
				if (row < MAXROWS - 1) {
					row = row + 1;

				}
			}
		}
		// ignores any keys that can not be entered into
		// the canvas or used to navigate or escape editing
		// and allows user to input another character
		else if (input == '\0') {
			input = _getch();
		}
		//ASCII codes between 32 and 126 are enterable characters 
		else if (32 <= input && input <= 126) {
			canvas[row][col] = input;
			cout << input;
		}
		// lets user input another character instead of exiting the loop
		gotoxy(row, col);
		input = _getch();

	}
}


void moveCanvas(char canvas[][MAXCOLS], int rowValue, int colValue)
{
	// Initializes temporary canvas
	char tempCanvas[MAXROWS][MAXCOLS];
	initCanvas(tempCanvas);

	for (int x = 0; x < MAXROWS; x++)
	{
		for (int y = 0; y < MAXCOLS; y++)
		{
			int totalRow = x + rowValue;
			int totalCol = y + colValue;

			// Makes changes on a temporary canvas
			if (totalRow < MAXROWS && totalCol < MAXCOLS && totalRow >= 0 && totalCol >= 0)
			{
				tempCanvas[x + rowValue][y + colValue] = canvas[x][y];
			}
		}
	}
	// Copies from temporary canvas back to the original canvas
	copyCanvas(canvas, tempCanvas);
}



void initCanvas(char canvas[][MAXCOLS])
{
	//fills in 2D Array with empty spaces
	for (int x = 0; x < MAXROWS; x++)
	{
		for (int y = 0; y < MAXCOLS; y++)
		{
			canvas[x][y] = ' ';
		}
	}
}


void displayCanvas(char canvas[][MAXCOLS])
{
	// Clear the screen
	gotoxy(0, 0);

	//displays canvas with right border
	for (int x = 0; x < MAXROWS; x++)
	{
		for (int y = 0; y < MAXCOLS; y++)
		{
			cout << canvas[x][y];
		}
		cout << "|" << endl;
	}

	//displays bottom border
	for (int x = 0; x < MAXCOLS; x++)
	{
		cout << "-";
	}
	cout << endl;
}


void copyCanvas(char to[][MAXCOLS], char from[][MAXCOLS])
{
	//for loop copies from array into to array
	for (int x = 0; x < MAXROWS; x++)
	{
		for (int y = 0; y < MAXCOLS; y++)
			to[x][y] = from[x][y];
	}
}


void saveCanvas(char canvas[][MAXCOLS])
{
	//Gets file name from the user. 
	char fileName[FILENAMESIZE];
	char filePath[FILENAMESIZE];
	cout << "Enter file that you want to save: ";

	// cin.getline checks to see if what the user has entered is no more than 240 characters
	// snprintf is used to write the string of the file path into the array.
	cin.getline(fileName, FILENAMESIZE - 15);
	snprintf(filePath, FILENAMESIZE, "SavedFiles\\%s.txt", fileName);

	//Checks to see if the txt file can be open for writting, if the file can not be open the error message will display.
	ofstream outFile;
	outFile.open(filePath);
	if (!outFile)
	{
		cerr << "Error: File cannot be written.\n";
		system("pause");
	}

	// Copies the characters in the canvas into the file.
	else
	{
		for (int x = 0; x < MAXROWS; x++)
		{
			for (int y = 0; y < MAXCOLS; y++)
			{
				outFile << canvas[x][y];
			}
			outFile << "\n";
		}

		// File Saved! is displayed after the file is written. 
		outFile.close();
		cout << "File Saved!\n";
		system("pause");
	}
}



void loadCanvas(char canvas[][MAXCOLS])
{
	//gets filename from the user.
	char fileName[FILENAMESIZE];
	char filePath[FILENAMESIZE];
	cout << "Enter file that you want to load: ";

	// cin.getline checks to see if what the user has entered is no more than 240 characters
	// snprintf is used to write the string of the file path into the array. 
	cin.getline(fileName, FILENAMESIZE - 15);
	snprintf(filePath, FILENAMESIZE, "SavedFiles\\%s.txt", fileName);

	//Checks to see if the txt file can be open, if the file can not be open the error message will display.
	ifstream inFile;
	inFile.open(filePath);
	if (!inFile)
	{
		cerr << "Error: File cannot be read.\n";
		system("pause");
	}

	// If file is open for reading, the characters from the file are copied in to the canvas.
	else
	{
		int row = 0;
		int col = 0;
		char c;

		//Reads character by character 
		c = inFile.get();

		// Fills canvas with white spaces to be able to load another file correctly.
		initCanvas(canvas);

		// Loop will continue to read the characters until it reaches the end of file. 
		// It also checks for '\n' characters and will not allow it to be stored in the array, 
		// stores and reads the first 80 characters into the array.
		while (!inFile.eof() && row < MAXROWS)
		{
			if (col < MAXCOLS && c != '\n')
			{
				canvas[row][col] = c;
				col++;
			}
			else if (c == '\n')
			{
				row++;
				col = 0;
			}

			c = inFile.get();
		}

		inFile.close();
	}
}