# Hangman
# a secret word is chosen
# player tries to guess it 1 letter at a time
# correct guesses reveal that letter in the word
# wrong guesses cost a life; 6 lives in total
# win = guess all letters; lose = run out of lives

import random
import sys

GAME_LEVELS = {
    "Easy": ["apple", "house", "river", "tiger", "bread", "smile", "chair", "music", "beach", "cloud"],
    "Medium": ["bicycle", "journey", "library", "lantern", "penguin", "volcano", "mystery", "compass", "diamond", "whisper"],
    "Hard": ["adventure", "hurricane", "laboratory", "telescope", "blueprint", "waterfall", "chameleon", "sapphire", "orchestra", "wilderness"],
    "Expert": ["juxtaposition", "kaleidoscope", "quintessential", "serendipity", "ephemeral", "labyrinthine", "obfuscation", "paradoxical", "magnanimous", "circumlocution"],
    "Impossible": ["syzygy", "floccinaucinihilipilification", "pneumonoultramicroscopicsilicovolcanoconiosis", "quizzify", "zymurgy", "xylophonist", "cryptozoology", "sphygmomanometer", "psammophile", "triskaidekaphobia"],
    "Evil": ["jazz", "fuzzy", "jinx", "zydeco", "quartz", "rhythms", "crypt", "fjord", "squawk", "buzzword"],
}

LEVELS = {
    1: "Easy",
    2: "Medium",
    3: "Hard",
    4: "Expert",
    5: "Impossible",
    6: "Evil",
}


def main():
    start = start_game()
    if not start:
        sys.exit()
    else:
        load_game()
    
    while True:
        difficulty = select_level()
        
        if difficulty == "Evil":
            print("\nEvil level".upper().center(32, "="))
            print("No hints")
        
        word_to_guess = generate_word(difficulty)
        
        play_round(word_to_guess, difficulty)
        
        play_again = go_again()
        if not play_again:
            end_game()
    
    
def start_game():
    """
    Prompt the user to start the game and return their choice as a boolean.
    
    Returns:
        bool: The user's response as a boolean.
    """
    while True:
        play = input("Would you like to play Hangman? (y/n)\n").casefold()
        if play in ["y", "n"]:
            return play == "y"
        else:
            print("\nInvalid entry. Please enter 'y' or 'n'.\n")
            
            
def load_game():
    """
    Display the game title and instructions.
    """
    print("HANGMAN".center(32, "="), "\n")
    print("Try to guess the word by guessing the letters.\nYou have 6 attempts.\nGood luck.\n")


def select_level():
    """
    Display the game levels and prompt the player to choose one. Return their selection.
    
    Returns:
        str: The game level the player selected.
    """
    print("\nLEVELS:\n")
    for index, level in LEVELS.items():
        print(f"{index}).\t{level.capitalize()}")
        
    valid_entries = [str(index) for index, level in enumerate(GAME_LEVELS.keys(), start=1)]
    while True:
        user_select = input("\nSelect level:\n")
        if user_select in valid_entries:
            return LEVELS[int(user_select)]
        else:
            print("Invalid entry. Please enter", ",".join(str(n) for n in LEVELS.keys()), ".")
            

def generate_word(difficulty):
    """
    Select and return a word for the given difficulty level.
    
    Args:
        difficulty (str): The difficulty level (e.g. 'Easy', 'Medium', 'Hard').
        
    Returns:
        str: A randomly chosen word in lowercase.
    """
    return random.choice(GAME_LEVELS[difficulty]).casefold()
    
    
def play_round(word_to_guess, difficulty):
    """
    Prompt the player to guess and input letters until they either guess the word or run out of lives.
    
    Args:
        word_to_guess (str): The word that the player attempts to guess.
        difficulty (str): The game level that the user is playing.
    """
    blanks = ["_"] * len(word_to_guess)
    for _ in blanks:
        print(_ + " ", end="")
    print("\n\nThe word has been generated. Try to guess it.\n")
    
    player_guesses = []
    lives = 6
    while lives > 0:
        guess = player_guess()
        if guess in player_guesses:
            print("\nYou already guessed that letter.\n")
        elif guess in word_to_guess:
            player_guesses.append(guess)
            print("\nCorrect")
            show_letter(guess, word_to_guess, blanks)
            if blanks == list(word_to_guess):
                print("\n\nCongratulations.\nYou guessed the word correctly.")
                reveal_word(word_to_guess)
                break
            else:
                continue
        else:
            player_guesses.append(guess)
            lives -= 1
            if lives >= 1:
                print(f"\nIncorrect. Try again.\nYou have {lives} lives left.")
                if lives <= 3:
                    if difficulty != "Evil":
                        want_hint = get_hint()
                        if want_hint:
                            reveal_letter(word_to_guess, blanks)
            else:
                print("\nSorry. You have run out of lives.\n")
                reveal_word(word_to_guess)
        print("\nYou've guessed:\t", ", ".join(player_guesses))
                
    
def player_guess():
    """
    Prompts the user to input a letter and return it after validating that it's a letter.
    
    Returns:
       str: The letter that the user has entered in lowercase.
    """
    while True:
        guess = input("\nEnter letter: ")
        if len(guess) == 1:
            if guess.isalpha():
                return guess.casefold()
            else:
                print("Please enter a letter of the alphabet.")
    
        else:
            print("Please enter only 1 letter.")
            
            
def show_letter(letter, word, blanks):
    """
    Reveal the letter in the word that the user has guessed correctly.
    
    Args:
        letter (str): The letter that the user has guessed.
        word (str): The word that the user is attempting to guess.
        blanks (list): A list containing placeholder values for the word the user is attempting to guess.
    """
    to_check = list(word)
    for index, value in enumerate(to_check):
        if value == letter:
            blanks[index] = value
                
    for _ in blanks:
        print(_ + " ", end="")
            
            
def go_again():
    """
    Ask the user if they want to play another round and return their response as a boolean.
    
    Returns:
        bool: The user's response as a boolean.
    """
    while True:
        again = input("\nWant to play another round? (y/n)\n").casefold()
        if again in ["y", "n"]:
            return again == "y"
        else:
            print("Please enter 'y' or 'n'.")
            
            
def reveal_word(word):
    """
    Reveal the word that the user was supposed to guess.
    
    Args:
        word (str): The word that the user was supposed to guess.
    """
    print(f"\nThe word to guess was {word.upper()}.\n")
    
    
def get_hint():
    """
    Ask the user whether they want a hint and return their response as a boolean.
    
    Returns:
        bool: The user's response as a boolean.
    """
    while True:
        play_hint = input("\nWant a hint? (y/n) ").casefold()
        if play_hint in ["y", "n"]:
            return play_hint == "y"
        else:
            print("Please enter 'y' or 'n'.")
            
            
def reveal_letter(word, blanks):
    """
    Reveal a letter in the word the user is supposed to guess.
    
    Args:
        word (str): The word that the user is supposed to guess.
        blanks (list): A list containing placeholder values for the word the user is supposed to guess.
    """
    letters = list(word)
    
    give_hint = False
    while not give_hint:
        reveal = random.choice(letters)
        for index, value in enumerate(letters):
            if value == reveal:
                if blanks[index] == "_":
                    blanks[index] = reveal
                    give_hint = True
    
    for _ in blanks:
        print(_ + " ", end="")
        
        
def end_game():
    """
    Display a short message before ending the game.
    """
    print("\nThanks for playing.")
    sys.exit()
        
            
if __name__ == "__main__":
    main()