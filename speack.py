import serial
import pyttsx3
import time
import random

# Initialize text-to-speech
engine = pyttsx3.init()

# Open serial connection with Arduino (change COM5 if needed)
ser = serial.Serial('COM5', 9600)  
time.sleep(2)  # Give time for Arduino to initialize

# Function to speak and print
def speak(text):
    print(text)
    engine.say(text)
    engine.runAndWait()

# Start the game
speak("Welcome to Matho Robot, where you have fun and learn math!")

# Ask for user's name
speak("What is your name?")
name = input("What is your name? ")
speak(f"Hi, {name}")

# Get ready!
speak("ARE YOU READY?! 1... 2... 3...")

# Initialize score counter
points = 0

while True:
    # Generate a simple summation question
    num1 = random.randint(1, 10)
    num2 = random.randint(1, 10)
    correct_answer = num1 + num2
    
    # Ask the question
    speak(f"What is {num1} plus {num2}? (or type 'q' to quit)")
    user_answer = input(f"{num1} + {num2} = ")

    # Check if user wants to quit
    if user_answer.lower() == 'q':
        speak(f"Good job {name}, you got {points} points!")
        break  # Exit the loop

    # Check if the answer is correct
    if user_answer.isdigit() and int(user_answer) == correct_answer:
        speak("Correct! Well done.")
        ser.write(b'1')  # Send 1 to Arduino
        points += 1  # Increase points
    else:
        speak("Oops! That's incorrect. Try again.")
        ser.write(b'0')  # Send 0 to Arduino

    time.sleep(4)  # Wait 4 seconds before next question

# Close serial connection
ser.close()