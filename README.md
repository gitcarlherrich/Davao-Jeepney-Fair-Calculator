# DavaoJeep – Davao City Jeepney Fare Calculator and Route Guide

## 1. Project Title

DavaoJeep: A Davao City Jeepney Fare Calculator and Route Guide

## 2. Project Description

DavaoJeep is a console-based application developed using the C programming language. It aims to help users calculate estimated jeepney fares and explore available jeepney routes and their corresponding stopovers within Davao City.

The program allows users to select a route, choose their origin and destination stops, identify their passenger type, and calculate the corresponding fare. It also provides information about applicable passenger discounts and fare computation rules.

DavaoJeep is designed to provide a simple and accessible way for users to understand jeepney routes and estimate their transportation expenses.

## 3. Objectives

The project aims to:

- Develop a console-based jeepney fare calculator using the C programming language.
- Provide a list of selected jeepney routes within Davao City.
- Display the stopovers available along each route.
- Calculate estimated fares based on the selected travel distance.
- Apply applicable fare discounts for students, senior citizens, and persons with disabilities (PWD).
- Provide users with basic information about jeepney fares and routes.

## 4. Features

DavaoJeep includes the following features:

### 4.1 Fare Calculator
Allows users to select a jeepney route, choose their starting and destination stops, and calculate the estimated fare.

### 4.2 Available Routes
Displays the available jeepney routes, their route categories, and travel directions.

### 4.3 Route Stopovers
Shows the stopovers associated with each selected route.

### 4.4 Fare Matrix
Displays the fare computation rules used by the application.

### 4.5 Passenger Discounts
Provides discounted fares for eligible passenger categories, including students, senior citizens, and PWD passengers.

### 4.6 Fare Receipt
Displays a summary of the selected route, origin, destination, travel distance, passenger type, discount, and calculated fare.

## 5. Available Route Categories

The application organizes its selected routes into five geographical categories.

### 5.1 Southern-Central

| No. | Route | Direction |
|---|---|---|
| 1 | Toril - Roxas | Southern to Central |
| 2 | Roxas - Toril | Central to Southern |
| 3 | Mintal - Roxas | Southern to Central |
| 4 | Roxas - Mintal | Central to Southern |
| 5 | Toril - Ecoland | Southern to Central |
| 6 | Ecoland - Toril | Central to Southern |
| 7 | Matina Crossing - Agdao | Southern to Central |
| 8 | Agdao - Matina Crossing | Central to Southern |

### 5.2 Central-Northern

| No. | Route | Direction |
|---|---|---|
| 9 | Claveria - Sasa | Central to Northern |
| 10 | Sasa - Claveria | Northern to Central |
| 11 | Buhangin - Bankerohan | Northern to Central |
| 12 | Bankerohan - Buhangin | Central to Northern |
| 13 | Panacan - Claveria | Northern to Central |
| 14 | Claveria - Panacan | Central to Northern |

### 5.3 Western-Central

| No. | Route | Direction |
|---|---|---|
| 15 | Calinan - Roxas | Western to Central |
| 16 | Roxas - Calinan | Central to Western |

### 5.4 Eastern-Central

| No. | Route | Direction |
|---|---|---|
| 17 | Bankerohan - Agdao | Central to Eastern |
| 18 | Agdao - Bankerohan | Eastern to Central |
| 19 | Maa - Bankerohan | Eastern to Central |
| 20 | Bankerohan - Maa | Central to Eastern |
| 21 | Maa - Agdao | Eastern to Central |
| 22 | Agdao - Maa | Central to Eastern |
| 23 | Matina Pangi - Roxas | Eastern to Central |
| 24 | Roxas - Matina Pangi | Central to Eastern |

### 5.5 Northern-Southern

| No. | Route | Direction |
|---|---|---|
| 25 | Panacan - SM City Davao | Northern to Southern |
| 26 | SM City Davao - Panacan | Southern to Northern |

*Note: The routes listed represent the routes included in the project's current implementation.*

## 6. Fare Computation and Discount Rules

The application uses the following fare computation settings:

| Fare Component | Amount |
|---|---:|
| Minimum fare | ₱14.00 |
| Base distance | First 4 km |
| Additional fare | ₱2.00 per succeeding kilometer |
| Fare rounding | Rounded up to the nearest ₱0.25 |

### 6.1 Fare Computation

The estimated fare is calculated based on the selected travel distance.

**Basic formula:**

For distances of 4 kilometers or less:

Fare = ₱14.00

For distances greater than 4 kilometers:

Fare = ₱14.00 + (Succeeding kilometers × ₱2.00)

The calculated fare is then rounded up to the nearest ₱0.25.

### 6.2 Passenger Discounts

The application includes the following passenger discount rates:

| Passenger Type | Discount |
|---|---:|
| Regular | No discount |
| Student | 20% |
| Senior Citizen | 20% |
| PWD | 20% |

Discounts are applied to the computed fare for eligible passengers.

## 7. Technologies Used

The project uses the following technologies and development tools:

- C Programming Language – Used to develop the application's main functionality and fare computation logic.
- GCC (GNU Compiler Collection) – Used to compile the C source code.
- Visual Studio Code – Used as the source code editor.
- Ubuntu on Windows Subsystem for Linux (WSL) – Used as the development and execution environment.
- **Git and GitHub** – Used for source code version control and project collaboration.

## 8. How to Compile and Run

### Prerequisites

Before running the application, make sure the following are installed:

- GCC compiler
- Ubuntu through WSL
- Git (optional, for cloning the repository)

### Step 1. Clone the Repository

```bash
git clone https://github.com/gitcarlherrich/Davao-Jeepney-Fair-Calculator.git
```

### Step 2. Navigate to the Project Directory

```bash
cd Davao-Jeepney-Fair-Calculator
```

### Step 3. Compile the Program

```bash
gcc fare.c -o fare -Wall -Wextra -std=c11
```

### Step 4. Run the Program

```bash
./fare
```

## 9. Project Structure

The project currently uses the following main files:

```text
Davao-Jeepney-Fair-Calculator/
│
├── fare.c
└── README.md
```

- fare.c – Contains the main C source code, including the menu, route information, stopovers, fare computation, and passenger discount logic.
- README.md – Contains the project's description, objectives, features, route categories, fare rules, technologies, and execution instructions.

## 10. Developers / Authors

DavaoJeep – Davao City Jeepney Fare Calculator and Route Guide

Developers:
- Sara Belga
- Crystal Cantero
- Carl Cuyos
- Viberly Angel Machon
- Ian Reinz Payosing
- Carl Heinrrich Saplan

CMSC 18 – Introduction to Computer Science

2026–2027

University of the Philippines Mindanao

---

*DavaoJeep is an academic project developed for educational purposes. Route information and fare estimates should be verified against current official transportation information before being used for actual travel.*