Davao Jeepney Fare Calculator

A console program written in C that helps commuters work out the jeepney fare in Davao City for a regular, student, senior citizen, or PWD passenger.

Final programming project for CMSC 18, S.Y. 2026-2027

Features (so far)
1. Main menu that repeats until the user chooses Exit

2. Fare calculation from a typed distance, with a boxed receipt

3. Passenger types: Regular, Student, Senior citizen, PWD (20% discount)

4. Fare matrix screen (1-10 km table) and discount information screen

5. Input validation: a distance of zero or less, a non-numeric entry, or an invalid menu choice shows an error and asks again

Fare rules
1. Minimum fare (first 4 km): PHP 14.00
Each additional km: PHP 2.00

2. Student, senior citizen, and PWD passengers get a 20% discount.

3. Regular passengers pay the full fare.

4. If the distance is within 4 km, the fare is the minimum fare. If it is longer, the per-km rate is added for each extra kilometer.

5. A partial kilometer is charged as a full kilometer (for example, 7.1 km is charged as 8 km).

6. Fares are rounded to the nearest peso.

7. Source: LTFRB fare matrix for Davao, effective September 28, 2026.

How to compile and run
You need a C compiler such as GCC (MinGW on Windows).
gcc fare.c -o fare

Then run it:
./fare

On Windows PowerShell, use .\fare instead.

How to use
1. Choose Compute a fare from the main menu.
2. Type the distance in kilometers. Decimals are allowed, such as 6.5.
3. Choose the passenger type (Regular, Student, Senior citizen, or PWD).
4. Read the receipt. Then compute another fare, or choose Exit to close the program.

If you type something invalid, the program shows an error message and asks again instead of closing.

Sample output
--------- Fare Summary ---------
Distance       : 6.5 km
Passenger type : Senior Citizen
Regular fare   : PHP 20.00
Discount       : 20%
TOTAL FARE     : PHP 16.00
--------------------------------

Authors
Sara Belga
Crystal Shane Cantero
Carl Cuyos
Viberly Angel Machon
Ian Reinz Payosing
Carl Herrich Saplan
