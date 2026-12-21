/* Game modes
 * SINGLE : single round
 * CLASSIC : 5 rounds; get high score
 * ARCADE : 1 round at each difficulty level
 */

/* SCORING SYSTEM
 * correct guess : +50 points
 * wrong guess : +0 points
 * streak bonus : each consecutive guess after the first : +25 points
 * flawless word (solved with no wrong guesses): +100
 * repeat flawless : +50 extra for each 
 * all words guessed : +150
 * lives left : +25 for each
 * perfect game : +150 
 */
 
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define NUM_LEVELS 6
#define LEN_WORDLIST 25
#define NUM_MODES 3

const char *const gameModes[NUM_MODES] = {"SINGLE", "CLASSIC", "ARCADE"};

const char *const difficultyLevels[NUM_LEVELS] = {"Easy", "Medium", "Hard", "Expert", "Extreme", "Impossible"};

const char *const easy_words[LEN_WORDLIST] = {"apple", "house", "river", "tiger", "bread", "smile", "chair", "music", "beach", "cloud", "plant", "stone", "water", "flame", "horse", "dream", "light", "table", "grass", "fruit", "clock", "heart", "sheep", "spoon", "train"};
const char *const medium_words[LEN_WORDLIST] = {"quirk", "blaze", "crisp", "dwarf", "plumb", "stomp", "gloom", "badge", "ivory", "prone", "clash", "thump", "vivid", "grief", "scorn", "flock", "swoop", "creep", "latch", "gleam", "hinge", "brisk", "lurch", "nymph", "truce"};
const char *const hard_words[LEN_WORDLIST] = {"crypt", "fjord", "waltz", "glyph", "myrrh", "psalm", "cynic", "quell", "abyss", "expel", "wryly", "usurp", "gaunt", "wrath", "synod", "brood", "cleft", "deity", "mirth", "singe", "opium", "vexed", "knell", "epoch", "throe"};
const char *const expert_words[LEN_WORDLIST] = {"enigma", "quartz", "arcane", "phlegm", "quorum", "zenith", "sphinx", "covert", "grotto", "wraith", "chasms", "eulogy", "fathom", "mantis", "jovial", "rancid", "sacred", "tundra", "vortex", "abject", "cobalt", "frugal", "opaque", "sultry", "thwart"};
const char *const extreme_words[LEN_WORDLIST] = {"zydeco", "quahog", "schism", "phylum", "sylvan", "chitin", "kismet", "squawk", "curlew", "fervid", "gauche", "impugn", "jejune", "limpid", "zephyr", "tocsin", "wigeon", "axioms", "befoul", "cajole", "dynamo", "exhume", "fiasco", "gibbet", "hurtle"};
const char *const impossible_words[LEN_WORDLIST] = {"floccinaucinihilipilification", "sesquipedalian", "pneumonoultramicroscopicsilicovolcanoconiosis", "zyzzyva", "syzygy", "quincunx", "logorrhea", "zeugma", "defenestration", "callipygian", "absquatulate", "xenotransplantation", "onomatopoeia", "pulchritude", "chthonic", "psithurism", "boustrophedon", "eleemosynary", "apophasis", "ultracrepidarian", "catachresis", "tintinnabulation", "dactylion", "petrichor", "floccose"};

const char *const *wordLists[NUM_LEVELS] = {easy_words, medium_words, hard_words, expert_words, extreme_words, impossible_words};

typedef struct {
	const char *const *words;
	int wordCount;
} WordList;

const WordList word_lists[NUM_LEVELS] = {{easy_words, LEN_WORDLIST}, {medium_words, LEN_WORDLIST}, {hard_words, LEN_WORDLIST}, {expert_words, LEN_WORDLIST}, {extreme_words, LEN_WORDLIST}, {impossible_words, LEN_WORDLIST}};


bool startGame(void)
{
	int c1, c2;
	
	while (true) {
		printf("\nWould you like to play Hangman? (y/n)\n>> ");
		
		c1 = getchar();
		
		if (c1 == EOF) {
			return false;
		}
		
		if (c1 == '\n') {
			printf("\nPlease enter 'y' or 'n'.\n");
			continue;
		}
		
		c2 = getchar();
		if (c2 != '\n') {
			printf("\nPlease enter 'y' or 'n'.\n");
			while (c2 != '\n' && c2 != EOF) {
				c2 = getchar();
			}
			continue;			
		}
		
		if (isalpha((unsigned char)c1)) {
			c1 = (char)tolower(c1);
			if (c1 == 'y' || c1 == 'n') return c1 == 'y';			
		}
		
		printf("\nPlease enter 'y' or 'n'.\n");
	}
}


void displayGameModes(void)
{
	printf("\nGAME MODES\n\n");
	for (int i = 0; i < NUM_MODES; i++) {
		printf("%d.\t%s\n", i + 1, gameModes[i]);
	}
	putchar('\n');
}


int selectGameMode(void)
{
	int gMode, c;
	
	displayGameModes();
	
	while (true) {
		printf("\nSelect game mode: ");
		int result = scanf("%d", &gMode);
		if (result == EOF) return -1;
		
		while ((c = getchar()) != '\n' && c != EOF);
		
		if (result == 1 && gMode > 0 && gMode <= NUM_MODES) return gMode;
		
		printf("\nPlease select a valid game mode.\n");
	}
}


void displayLevels(void)
{
	printf("\n\nGAME LEVELS\n\n");
	for (int i = 0; i < NUM_LEVELS; i++) {
		printf("%d.\t%s\n", i + 1, difficultyLevels[i]);
	}
	putchar('\n');
}


int selectLevel(void)
{
	int choice, c;
	displayLevels();
	
	while (true) {
		printf("\nSelect difficulty level:\n>> ");
		int result = scanf("%d", &choice);
		if (result == EOF) return -1;
		
		while ((c = getchar()) != '\n' && c != EOF);
		
		if (result == 1 && choice > 0 && choice <= NUM_LEVELS) return choice;
		
		printf("\nPlease select a valid game level.\n");
	}
}


int assignLives(int level)
{
	switch (level) {
		case 1:
		case 2:
		case 3:
		{
			return 5;
		}
		case 4:
		case 5:
		{
			return 6;
		}
		case 6:
		{
			return 7;
		}
		default:
		{
			return -1;
		}
	}
}


/*
const char *getWord1(const char *const wordArrs[], int level, int wordlistLen)
{
	if (level <= 0 || lenWordlist <= 0) return NULL;
	
	int index = rand() % wordlistLen;
	return wordArrs[level - 1][index];
} */


const char *getWord(const WordList lists[], int numLists, int level)
{
	if (level < 1 || level > numLists) return NULL;
	
	const WordList *list = &lists[level - 1];
	if (list->wordCount <= 0) return NULL;
	
	return list->words[rand() % list->wordCount];
}


void createBlankArr(char *blankArr, size_t blankArrLen)
{
	memset(blankArr, '_', blankArrLen - 1);
	blankArr[blankArrLen - 1] = '\0';
}


void displayBlankArr(const char *blankArr, size_t blankArrLen)
{
	printf("\n [ ");
	for (size_t i = 0; i < blankArrLen; i++) {
		printf(" %c ", blankArr[i]);
	}
	printf("] \n");
}


char getPlayerGuess()
{
	int char1, char2;
	
	while (true) {
		printf("\nEnter a letter ::");
		
		char1 = getchar();
		if (char1 == EOF) {
			return '\0';
		}
		
		if (char1 == '\n') {
			printf("\nPlease enter a single letter.\n");
			continue;
		}
		
		char2 = getchar();
		if (char2 != '\n') {
			printf("\nPlease enter a single letter.\n");
			while (char2 != '\n' && char2 != EOF) {
				char2 = getchar();
			}
			continue;
		}
		
		if (isalpha((unsigned char)char1)) {
			return (char)tolower(char1);
		}
		
		printf("\nPlease enter a single letter.\n");
	}
}


bool checkLetter(char letter, const char *word, size_t wordLen)
{
	for (int i = 0; i < (int)wordLen; i++) {
		if (letter == word[i]) return true;
	}
	return false;
}


void fillBlankArr(char letter, const char *word, size_t wordLen, char *blankArr)
{
	for (int i = 0; i < (int)wordLen; i++) {
		if (letter == word[i]) blankArr[i] = word[i];
	}
}


void drawhLine(void)
{
	putchar('\n');
	for (int i = 0; i < 60; i++) {
		putchar('_');
	}
	putchar('\n');
}


void showGuessedLetters(const char *guessedLetters, int guessedLettersLen)
{
	printf("\nPlayer guesses :: [");
	for (int i = 0; i < guessedLettersLen; i++) {
		printf(" %c ", guessedLetters[i]);
	}
	printf("]\n");
	
}


int playRound_Single(void)
{
	int gLevel = selectLevel();
	if (gLevel == -1) { printf("\n... difficulty level not selected ...\n"); return 1; }
	printf("\nDIFFICULTY :: \t%s\n", difficultyLevels[gLevel - 1]);
	
	int pLives = assignLives(gLevel);
	
	//generate word
	srand((unsigned)time(NULL));
	const char *gameWord = getWord(word_lists, NUM_LEVELS, gLevel);
	size_t gameWordLen = strlen(gameWord) + 1;
	
	//convert word to uppercase
	char *gameWordUpper = malloc(gameWordLen * sizeof(char));
	if (!gameWordUpper) { printf("\n Memory allocation failed ...\n"); return 1; }
	
	for (size_t i = 0; i < gameWordLen; i++) {
		gameWordUpper[i] = toupper((unsigned char)gameWord[i]);
	}
	
	//create a blank array that will get filled as the player guesses the letters
	char *blanks = malloc(gameWordLen * sizeof(char));
	if (!blanks) { printf("\n Memory allocation failed ...\n"); return 1; }
	createBlankArr(blanks, gameWordLen);
	
	printf("\n The computer has generated a word ... Try to guess it \n");
	printf(" You have %d lives \n", pLives);
	
	char *guessed = NULL;
	int countAttempts = 0;
	int streak = 0; //num of successive correct guesses by the player
	int score = 0;
	
	while (strcmp(blanks, gameWord) != 0 && pLives > 0) {
		drawhLine();
		putchar('\n');
		printf("\n < %d lives left > \n", pLives);
		putchar('\n');
		displayBlankArr(blanks, gameWordLen);
		
		if (guessed) { showGuessedLetters(guessed, countAttempts + 1); }
		
		char guess = getPlayerGuess();
		
		//check if player has already guessed that word
		bool alreadyGuessed = false;
		if (guessed) {
			for (int i = 0; i < countAttempts; i++) {
				if (guessed[i] == guess) { alreadyGuessed = true; break; }
			}
		}
		if (alreadyGuessed) {
			printf("\n Looks like you already guessed that letter! ... Try another one! \n");
			continue;
		}
		
		//add player's guess to list of already guessed letters
		char *temparr = realloc(guessed, ((countAttempts + 1) * sizeof(char)));
		if (!temparr) {
			printf("\n Memory allocation failed ...\n");
			free(guessed);
			return 1;
		}
		guessed = temparr;
		guessed[countAttempts] = guess;
		
		//check if player's guess is in the word to guess
		if (checkLetter(guess, gameWord, gameWordLen)) {
			fillBlankArr(guess, gameWord, gameWordLen, blanks);
			int points = 50 + (streak * 25); //points scored for each correct guess
			score += points;
			printf("\n Correct guess! ... + %d points ...\n", points);
			streak++;
			
		}
		else {
			printf("\n Incorrect! ... You lose a life ...\n");
			pLives--;//lose a life after incorrect guess
			streak = 0;//reset streak to 0 after incorrect guess
		}
		drawhLine();
		countAttempts++;
	}
	
	if (strcmp(gameWord, blanks) == 0) {
		printf("\n Congratulations! ... You were able to guess the word ...\n");
	}
	else {
		printf("\n Sorry! ... You ran out of lives ...\n");
	}
	
	if (streak == 5) score += 100; //flawless word bonus
	
	printf("\n\n You scored %d points ...\n", score);
	printf("\n Word to guess :\t%s ...\n", gameWordUpper); //reveal the word to the player
	drawhLine();
	
	free(gameWordUpper);
	free(blanks);
	free(guessed);
	return 0;	
}


int playRound_Classic(void)
{
	int rounds = 5;
	
	int gLevel = selectLevel();
	if (gLevel == -1) { printf("\n Difficulty level not selected ...\n"); return 1; }
	//printf("\nDIFFICULTY :: %s\n", difficultyLevels[gLevel - 1]);
	
	int pLives = assignLives(gLevel);
	int score = 0;
	int num_flawless_rounds = 0;
	int gotWord = 0;

    //play 5 rounds
    for (int i = 0; i < rounds; i++) {
		printf("\nDIFFICULTY :: \t%s\n", difficultyLevels[gLevel - 1]);
				
	    //generate word
		srand((unsigned)time(NULL));
		const char *gameWord = getWord(word_lists, NUM_LEVELS, gLevel);
		size_t gameWordLen = strlen(gameWord) + 1;
	
		//convert word to uppercase
		char *gameWordUpper = malloc(gameWordLen * sizeof(char));
		if (!gameWordUpper) { printf("\n Memory allocation failed ...\n"); return 1; }
	
		for (size_t i = 0; i < gameWordLen; i++) {
			gameWordUpper[i] = toupper((unsigned char)gameWord[i]);
		}
	
		//create a blank array that will get filled as the player guesses the letters
		char *blanks = malloc(gameWordLen * sizeof(char));
		if (!blanks) { printf("\n Memory allocation failed ...\n"); return 1; }
		createBlankArr(blanks, gameWordLen);
	
		printf("\n The computer has generated a word ... Try to guess it ...\n");
		//printf("... You have %d lives ...\n", pLives);
	
		char *guessed = NULL;
		int countAttempts = 0;
		int streak = 0; //num of successive correct guesses by the player
		//int score = 0;
	
		while (strcmp(blanks, gameWord) != 0 && pLives > 0) {
			drawhLine();
			putchar('\n');
			printf("\n < %d lives left > \t\t  SCORE :: [ %d points ] \n", pLives, score);
			putchar('\n');
			displayBlankArr(blanks, gameWordLen);
			if (guessed) { showGuessedLetters(guessed, countAttempts + 1); }
		
			char guess = getPlayerGuess();
		
			//check if player has already guessed that word
			bool alreadyGuessed = false;
			if (guessed) {
				for (int i = 0; i < countAttempts; i++) {
					if (guessed[i] == guess) { alreadyGuessed = true; break; }
				}
			}
			if (alreadyGuessed) {
				printf("\n Looks like you already guessed that letter! ... Try another one ...\n");
				continue;
			}
		
			//add player's guess to list of already guessed letters
			char *temparr = realloc(guessed, ((countAttempts + 1) * sizeof(char)));
			if (!temparr) {
				printf("\n Memory allocation failed ...\n");
				free(guessed);
				return 1;
			}
			guessed = temparr;
			guessed[countAttempts] = guess;
		
			//check if player's guess is in the word to guess
			if (checkLetter(guess, gameWord, gameWordLen)) {
				fillBlankArr(guess, gameWord, gameWordLen, blanks);
				int points = 50 + (streak * 25); //points scored for each correct guess
				score += points;
				printf("\n Correct! ... + %d points ...\n", points);
				streak++;
			}
			else {
				printf("\n Incorrect! ... You lose a life ...\n");
				pLives--;//lose a life after incorrect guess
				streak = 0;//reset streak to 0 after incorrect guess
			}
			countAttempts++;
		}
	
		if (strcmp(gameWord, blanks) == 0) {
			printf("\n... Congratulations! ... You were able to guess the word ...\n");
			gotWord++;
		}
		else {
			printf("\n... Sorry! ... You didn't get it ! ...\n");
		}
	
		if (streak == assignLives(gLevel)) {
			score += 100; //flawless round bonus
			num_flawless_rounds++;
		}
	
		printf("\n\n... You scored %d points ...\n", score);
		printf("\n... word to guess :\t%s ...\n", gameWordUpper); //reveal the word to the player
		drawhLine();
		pLives++; //+1 life after each round
	
		free(gameWordUpper);
		free(blanks);
		free(guessed);
	}
	//compute score
	score += (25 * pLives);//bonus for num of remaining lives
	if (num_flawless_rounds > 1) score += num_flawless_rounds * 50;//num of flawless rounds bonus 
	if (num_flawless_rounds == rounds) score += 150; //perfect game bonus
	if (gotWord == rounds) score += 150;//bonus for getting all the words
	
	printf("\n... You scored %d points ... wow! ...\n", score);
	
	return 0;	
}


int playRound_Arcade(void)
{
	int rounds = NUM_LEVELS;
	int score = 0;
	int flawlessRounds = 0;
	int gotWord = 0;
	
	//play a round of all levels
	//start from easy to impossible
	for (int i = 0; i < NUM_LEVELS; i++) {//loop thru all levels
		printf("\n\n \t<< ROUND %d >> \t\t DIFFICULTY :: \t%s \n", i + 1, difficultyLevels[i]); //display the current difficulty level
		
		//generate word and create blank array to be filled by the user's guesses
		srand((unsigned)time(NULL));
		const char *gameWord = getWord(word_lists, NUM_LEVELS, i + 1);
		size_t gameWordLen = strlen(gameWord) + 1;
		
		char *gameWordUpper = malloc(gameWordLen * sizeof(char));
		if (!gameWordUpper) { printf("\nMemory allocation failed.\n"); return 1; }
		for (size_t i = 0; i < gameWordLen; i++) {
			gameWordUpper[i] = toupper((unsigned char)gameWord[i]);
		}
		
		char *blanks = malloc(gameWordLen * sizeof(char));
		if (!blanks) { printf("\nMemory allocation failed.\n"); return 1; }
		createBlankArr(blanks, gameWordLen);
		
		printf("\n The computer has generated a word ... try to guess it ...\n");
		
		//assign lives and display to player
		int pLives = assignLives(i + 1);
		printf("\n you have %d lives ...\n", pLives);
		
		char *guessed = NULL;
		int countAttempts = 0;
		int streak = 0;
		
		while (strcmp(blanks, gameWord) != 0 && pLives > 0) {
			drawhLine();
			putchar('\n');
			printf("\n < %d lives left > \t\t SCORE :: [ %d points ] \n", pLives, score);
			putchar('\n');
			displayBlankArr(blanks, gameWordLen);
			if (guessed) showGuessedLetters(guessed, countAttempts + 1);
			
			char guess = getPlayerGuess();
			
			//check if player has already guessed the letter
			bool alreadyGuessed = false;
			if (guessed) {
				for (int i = 0; i < countAttempts; i++) {
					if (guessed[i] == guess) { alreadyGuessed = true; break; }
				}
			}
			if (alreadyGuessed) {
				printf("\n Looks like you've already guessed that letter ... try another one ...\n");
				continue;
			}
			
			//add player's guess to array of already guessed letters
			char *temp = realloc(guessed, ((countAttempts + 1) * sizeof(char)));
			if (!temp) { printf("\nMemory allocation failed.\n"); free(guessed); return 1; }
			guessed = temp;
			guessed[countAttempts] = guess;
			
			//check if player's guess is correct
			if (checkLetter(guess, gameWord, gameWordLen)) {
				fillBlankArr(guess, gameWord, gameWordLen, blanks);
				int points = 50 + (streak * 25);
				score += points;
				streak++;
				printf("\n Correct ... + %d points ...\n", points);
			}
			else {
				printf("\n Incorrect ... you lose a life ...\n");
				pLives--;
				streak = 0;				
			}
			drawhLine();
			countAttempts++;
		}
		
		//check if player was able to guess the word
		if (strcmp(blanks, gameWord) == 0) {
			printf("\n Congratulations! You got it ...\n");
			gotWord++;
		}
		else {
			printf("\n Sorry! You didn't get it ...\n");
		}
		
		if (streak == assignLives(i + 1)) {
			score += 100;
			flawlessRounds++;
		}
		
		score += (25 * pLives);//bonus for num of remaining lives
		
		printf("\n Word to guess :: \t%s ...\n", gameWordUpper);
		
		free(gameWordUpper);
		free(blanks);
		free(guessed);
	}
	//compute score	
	if (flawlessRounds > 1) score += flawlessRounds * 50;//num of flawless rounds bonus 
	if (flawlessRounds == rounds) score += 150; //perfect game bonus
	if (gotWord == rounds) score += 150;//bonus for getting all the words
	
	printf("\n... You scored %d points ... wow! ...\n", score);
	
	return 0;
}


char goAgain(void)
{
	int c1, c2;
	
	while (true) {
		printf("\n... want to play again? (y/n) >> ");
		
		c1 = getchar();
		if (c1 == EOF) return '\0';
		if (c1 == '\n') { printf("\nPlease enter 'y' or 'n'.\n"); continue; }
		
		c2 = getchar();
		if (c2 != '\n') {
			printf("\nPlease enter 'y' or 'n'.\n");
			while (c2 != '\n' && c2 != EOF) {
				c2 = getchar();
			}
			continue;
		}
		
		if (isalpha((unsigned char)c1)) {
			c1 = (char)tolower(c1);
			if (c1 == 'y' || c1 == 'n') return c1;
		}
		
		printf("\nPlease enter 'y' or 'n'.\n");
	}
}



int main(void)
{
	if (!startGame()) {
		printf("\n... Next time, maybe! ...\n");
		return 1;
	}
	
	printf("\n>>> HANGMAN <<<\n"); //display message if user accepts game
		
	int gmode = selectGameMode();
	
	switch (gmode) {
		case 1:
		{			
			printf("\n\n > > > %s MODE < < < \n", gameModes[gmode - 1]);
			printf(" (play a single round of Hangman) \n\n");

			char p;
			while (true) {
				int play = playRound_Single();
				if (play == 1) return 1;
				
				p = goAgain();
				if (p == 'n') { printf("\n... maybe next time ...\n"); break; }
			}
			break;
		}
		case 2:
		{			
			printf("\n\n > > > %s MODE < < < \n", gameModes[gmode - 1]);
			printf(" (play 5 rounds of Hangman ... how many words can you get right?) \n\n");
			
			char p;
			while (true) {
				int play = playRound_Classic();
				if (play == 1) return 1;
				
				p = goAgain();
				if (p == 'n') { printf("\n... maybe next time ...\n"); break; }
			}
			break;		    
		}
		case 3:
		{
			printf("\n\n > > > %s MODE < < < \n", gameModes[gmode - 1]);
			printf(" (play a round at each difficulty level ... how many words can you get?) \n\n");
			
			char p;
			while (true) {
				int play = playRound_Arcade();
				if (play == 1) return 1;
				
				p = goAgain();
				if (p == 'n') { printf("\n... maybe next time ...\n"); break; }
			}			
			break;
		}
		default:
		{
			return 1;
		}
	}
	
	printf("\n Thanks for playing! ... Hope you had fun! ...\n");
	return 0;
}
		
