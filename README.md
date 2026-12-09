Davao City Jeepney Fare Calculator

Final project for CMSC 18, S.Y. 2026-2027, University of the Philippines Mindanao.

Authors
Sara Belga
Crystal Shane Cantero
Carl Cuyos
Viberly Angel Machon
Ian Reinz Payosing
Carl Herrich Saplan

Description

This is a C program that computes the fare for a traditional jeepney ride on the Southern to Central Davao routes. The passenger chooses a route, a boarding stop and a drop-off stop, then a passenger type. The program shows a receipt with the route, the stops, the distance ridden, the passenger type and the fare.

A passenger does not have to ride the whole route. For example, a passenger on the Mintal - Roxas jeepney may board at Catalunan Pequeno, and the fare is computed only for the distance from Catalunan Pequeno to the drop-off stop.

Modern jeepneys are not covered. Only the traditional jeepney fare is used.

Features

Compute a fare (route, boarding stop, drop-off stop, passenger type)
View routes and stops, with each stop's distance from the start of the route
Fare matrix for 1 to 10 km
Discount information
Exit

The program checks every input. It rejects letters, numbers out of range and input that is too long, and it asks again.

Fare Rules

Item	Rule
Minimum fare	PHP 14.00 for the first 4 km
Succeeding distance	PHP 2.00 per km after the first 4 km
Distance	Exact distance between the two stops, not rounded to whole km (for example, 2.6 km is 2.6 km)
Discount	20% for students, senior citizens and PWDs
Rounding	Every fare is rounded up to the next 25 centavos (for example, PHP 11.20 becomes PHP 11.25)

How the fare is computed:

if distance <= 4 km:   fare = 14.00
otherwise:             fare = 14.00 + 2.00 x (distance - 4)

discounted fare = fare x 0.80
final fare      = fare rounded up to the next 25 centavos

Routes and Stops

Distances are measured from the first stop of each route.

Toril - Roxas (Southern to Central)
No.	Stop	Distance
1	Toril	0.0 km
2	Ulas	7.4 km
3	Bangkal	9.0 km
4	Matina Crossing	10.9 km
5	SM City Davao / Ecoland	13.9 km
6	Bolton Bridge	14.7 km
7	Felcris Centrale	15.6 km
8	Quezon Boulevard	17.0 km
9	Claveria / C.M. Recto Avenue	20.3 km
10	Roxas Avenue	20.6 km

Roxas - Toril (Central to Southern)
No.	Stop	Distance
1	Roxas Avenue	0.0 km
2	Ponciano (C. Bangoy) Street	1.0 km
3	Elpidio Quirino Avenue	2.3 km
4	Bankerohan (Quirino Extension)	3.8 km
5	Generoso (Bankerohan) Bridge	4.2 km
6	Matina Crossing	6.3 km
7	Bangkal	8.2 km
8	Ulas	9.8 km
9	Toril	17.3 km

Mintal - Roxas (Southern to Central)
No.	Stop	Distance
1	Mintal	0.0 km
2	Catalunan Pequeno	4.8 km
3	Ulas	7.4 km
4	Bangkal	9.0 km
5	Matina Crossing	10.9 km
6	SM City Davao / Ecoland	13.9 km
7	Bolton Bridge	14.7 km
8	Felcris Centrale	15.6 km
9	Quezon Boulevard	17.0 km
10	Roxas Avenue	18.8 km

Roxas - Mintal (Central to Southern)
No.	Stop	Distance
1	Roxas Avenue	0.0 km
2	Ponciano Street	1.0 km
3	Quirino Avenue	2.3 km
4	Quirino Extension / Bankerohan	3.8 km
5	Bankerohan Bridge	4.2 km
6	Matina Crossing	6.3 km
7	Bangkal	8.2 km
8	Ulas	9.8 km
9	Catalunan Pequeno	12.4 km
10	Mintal	17.2 km

Notes on the routes

The two directions of a route have different total distances (for example, Toril - Roxas is 20.6 km but Roxas - Toril is 17.3 km). The jeepneys follow different roads in each direction, so each direction is stored as its own route.
Toril - Roxas passes Claveria / C.M. Recto Avenue before Roxas Avenue, while Mintal - Roxas goes from Quezon Boulevard to Roxas Avenue directly. This is why Roxas Avenue is at 20.6 km on one route and 18.8 km on the other.

Sources

Routes, stops and distances: The routes, stops and distances between stops were measured by a member of our group using Google Maps on [DATE MEASURED].
Fare rates: The PHP 14.00 minimum fare for the first 4 km and the PHP 2.00 per succeeding km for traditional jeepneys, and the 20% discount, follow the LTFRB-Davao fare adjustment for traditional jeepneys, which took effect in September 2026.
SunStar Davao, "Rising fuel costs force fare hikes across Davao Region": https://www.sunstar.com.ph/davao/rising-fuel-costs-force-fare-hikes-across-davao-region
(https://www.sunstar.com.ph/davao/rising-fuel-costs-force-fare-hikes-across-davao-region)

How to Compile and Run

You need a C compiler such as GCC.

gcc fare.c -o fare
./fare

On Windows, run fare.exe instead of ./fare.

Sample Session

Student riding the Mintal - Roxas jeepney from Catalunan Pequeno to Roxas Avenue:

+---------------------------------------------------+
|                   FARE RECEIPT                    |
+---------------------------------------------------+
| Route          : Mintal - Roxas                   |
| Direction      : Southern to Central              |
| Boarding stop  : Catalunan Pequeno                |
| Drop-off stop  : Roxas Avenue                     |
| Distance       : 14.0 km                          |
| Passenger type : Student                          |
| Regular fare   : PHP 34.00                        |
| Discount       : 20%                              |
| TOTAL FARE     : PHP 27.25                        |
+---------------------------------------------------+

Test Cases
Route	Boarding stop	Drop-off stop	Distance	Regular fare	Discounted fare
Mintal - Roxas	Catalunan Pequeno	Ulas	2.6 km	PHP 14.00	PHP 11.25
Mintal - Roxas	Mintal	Catalunan Pequeno	4.8 km	PHP 15.75	PHP 12.50
Toril - Roxas	Toril	Ulas	7.4 km	PHP 21.00	PHP 16.75
Mintal - Roxas	Catalunan Pequeno	Roxas Avenue	14.0 km	PHP 34.00	PHP 27.25
Roxas - Toril	Roxas Avenue	Toril	17.3 km	PHP 40.75	PHP 32.50
Mintal - Roxas	Mintal	Roxas Avenue	18.8 km	PHP 43.75	PHP 35.00
Toril - Roxas	Toril	Roxas Avenue	20.6 km	PHP 47.25	PHP 38.00


Assumptions and Limitations
Only traditional jeepneys are supported.
Passenger types are Regular, Student, Senior citizen and PWD. The last three get the same 20% discount.
A passenger can only ride forward along a route, so the drop-off stop must come after the boarding stop.
Distances are measured by our group on Google Maps and may differ slightly from the actual road distance.
"Catalunan Pequeno" is written without the letter "n with tilde" so that it prints correctly in the Windows terminal.
Fare rates follow the LTFRB rates at the time of writing and may change if LTFRB issues a new fare matrix.