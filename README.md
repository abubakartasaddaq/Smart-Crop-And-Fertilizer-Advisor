# Smart Crop & Fertilizer Advisor

**Project report and user guide**

| | |
|---|---|
| **Course** | CS1002 - Programming Fundamentals (BS-SE-1B), FAST NUCES, Lahore |
| **Group members** | Muhammad Abubakar (26L-3075), Taha Awan (26L-3097) |
| **Instructor** | Anosha Khan |
| **TA** | Muaaz Imran |
| **Language / IDE** | C++ (Microsoft Visual Studio, Windows) |
| **Source file** | `Crops_and_fertilizer_advisor.cpp` |

---

## Table of contents

1. [Introduction](#1-introduction)
2. [Problem we are solving](#2-problem-we-are-solving)
3. [How we are solving it](#3-how-we-are-solving-it)
4. [Features](#4-features)
5. [About the code](#5-about-the-code)
6. [Data structures used](#6-data-structures-used)
7. [Methods and algorithms used](#7-methods-and-algorithms-used)
8. [Graphics: how and why](#8-graphics-how-and-why)
9. [File handling](#9-file-handling)
10. [Input validation](#10-input-validation)
11. [Testing](#11-testing)
12. [Limitations](#12-limitations)
13. [How to run the project](#13-how-to-run-the-project)
14. [Using the program](#14-using-the-program)
15. [Troubleshooting](#15-troubleshooting)

---

## 1. Introduction

Smart Crop & Fertilizer Advisor is a menu-driven C++ console program that helps farmers and small landowners find out **how much fertilizer** their land needs and **which products** to buy.

The user enters the size of the land in a unit they know (acre, kanal, marla, hectare or square meters) and chooses a crop. The program converts the area into acres, calculates the quantity of urea, DAP and potash, suggests products and companies from a stored list, estimates the total cost, and shows when the fertilizer should be applied.

## 2. Problem we are solving

Many farmers and small growers decide the fertilizer type and quantity from habit or from a shopkeeper's advice. This causes three problems:

- **Different land units.** Land is measured in acre, kanal, marla, hectare and square meters, so it is hard to calculate the correct quantity for a given area by hand.
- **Wrong quantity.** Too little fertilizer reduces the yield. Too much wastes money and can harm the soil.
- **No single place for the full picture.** The farmer has to separately work out the quantity, find suitable products, compare prices and plan when to apply them.

## 3. How we are solving it

Our program brings all of this into one console application, in a few steps:

1. The user enters the area and chooses a unit. The program **converts it to acres** (the standard unit) using fixed conversion factors.
2. The user chooses a **crop** and a **season**. If the crop does not suit the season, a warning is shown.
3. The user can optionally choose a **soil type**, which adjusts the quantity.
4. The program **calculates the quantity** of urea, DAP and potash in kg and in 50 kg bags.
5. The user picks a **product** (brand, company, price) for each fertilizer from a stored list that can be **sorted by price or by name**.
6. The program calculates the **total estimated cost** and shows an **application schedule**.
7. The result is **saved to history** so it can be viewed again after the program is closed.

An **administrator** can add, update and delete crops and products, so the data can be kept up to date without changing the code.

### Formulas used

| What | Formula |
|---|---|
| Area in acres | `area x conversion factor` (see the table in section 14) |
| Quantity of a fertilizer (kg) | `kg per acre of the crop x acres x soil factor` |
| Bags needed | `kg / 50`, rounded **up** to a whole bag |
| Cost of one fertilizer | `bags x price of one bag` |
| Total cost | `urea cost + DAP cost + potash cost` |
| One urea dose | `total urea kg / number of urea doses` |

Soil factor: sandy = 1.10, clay = 0.95, loamy or skipped = 1.00.

## 4. Features

| # | Feature | Where in the program |
|---|---|---|
| 1 | User registration and login (3 attempts) | Main menu |
| 2 | Land area input with validation | New recommendation |
| 3 | Unit selection and conversion (acre, kanal, marla, hectare, square meters) | New recommendation |
| 4 | Crop selection | New recommendation |
| 5 | Season selection with a warning for a mismatch | New recommendation |
| 6 | Soil type (optional) | New recommendation |
| 7 | Fertilizer recommendation (urea, DAP, potash) | New recommendation |
| 8 | Quantity calculation in kg and bags | New recommendation |
| 9 | Company and product suggestion with prices | New recommendation |
| 10 | Estimated cost | New recommendation |
| 11 | Application schedule | New recommendation |
| 12 | Search crops and fertilizers by name | User menu |
| 13 | Sort products by price or name (bubble sort) | User menu / New recommendation |
| 14 | Recommendation history | User menu |
| 15 | Admin data management (add, update, delete) with duplicate ID check | Admin menu |
| 16 | Save and load records using text files | Automatic |

## 5. About the code

The whole program is in one source file. It is organised into small functions, each doing one job. The main groups are:

| Group | Functions |
|---|---|
| **Screen and colours** | `setColor`, `drawLine`, `boxLine`, `banner`, `newScreen`, `waitKey`, `showError`, `showSuccess`, `showInfo`, `menuItem`, `title` |
| **Reading input safely** | `readInt`, `readAmount`, `readWord`, `readLine` |
| **Text and checking helpers** | `toLowerText`, `containsText`, `validPhone`, `isLeapYear`, `validDate` |
| **Finding and naming** | `findCrop`, `findProduct`, `typeName`, `seasonName` |
| **Calculations** | `toAcres`, `bagsNeeded` |
| **Files** | `fileExists`, `saveCrops`, `saveProducts`, `saveUsers`, `loadCrops`, `loadProducts`, `loadUsers`, `createDefaultCrops`, `createDefaultProducts`, `loadAll`, `saveHistory`, `viewHistory` |
| **Users** | `registerUser`, `loginUser`, `adminLogin` |
| **Showing data** | `showCrops`, `printShownProducts`, `showAllProducts` |
| **Sorting and searching** | `buildSortedList`, `searchRecords`, `chooseProduct` |
| **Admin operations** | `addCrop`, `updateCrop`, `deleteCrop`, `addProduct`, `updateProduct`, `deleteProduct` |
| **Menus** | `adminMenu`, `userMenu`, `main` |

### How the program flows

```
main()
 |-- loadAll()                      loads the data files (or creates sample data)
 |-- Main menu loop
      |-- Register  -> registerUser()
      |-- User login -> loginUser() -> userMenu()
      |        |-- New recommendation -> newRecommendation()
      |        |-- View history       -> viewHistory()
      |        |-- Search             -> searchRecords()
      |        |-- View products      -> showAllProducts()
      |-- Admin login -> adminLogin() -> adminMenu()
      |        |-- add / update / delete crops and products
      |-- Exit
```

### Concepts from the course used in the code

Functions, arrays, loops (`for`, `while`, `do-while`), conditions (`if`, `else if`), searching, sorting, string handling, input validation and file handling. The program does not use structures, classes or dynamic arrays.

## 6. Data structures used

We store all records in **fixed-size global arrays**. Each kind of record is kept in several arrays of the same size, where **the same index in every array belongs to the same record** (these are called *parallel arrays*).

| Record | Arrays | Maximum size |
|---|---|---|
| **Crops** | `cropId[]`, `cropName[]`, `cropSeason[]`, `ureaPerAcre[]`, `dapPerAcre[]`, `potashPerAcre[]`, `ureaSplits[]` | 30 (`maxCrops`) |
| **Products** | `prodId[]`, `prodName[]`, `prodCompany[]`, `prodType[]`, `prodPrice[]` | 50 (`maxProducts`) |
| **Users** | `userName[]`, `userPhone[]` | 50 (`maxUsers`) |
| **Display order** | `shownList[]` | 50 |

For example, crop number 2 in the list is described by `cropId[2]`, `cropName[2]`, `cropSeason[2]` and so on.

Other global variables:

- `cropCount`, `prodCount`, `userCount` - how many records are currently stored.
- `bagSize` - the size of one bag (50 kg).
- `adminPassword` - the admin password.

**Why arrays?** The size of the data is small and known in advance, so fixed-size arrays are simple, fast and enough. They also match the Programming Fundamentals concepts of the course.

**The `shownList[]` array.** It holds **indexes** of products in the order they should be displayed. When we sort products, we sort this array of indexes and **not the real product arrays**. This keeps the original data safe and avoids moving five arrays around every time.

Other small details:

- `cropSeason[]` stores one letter per crop: `R` = Rabi, `K` = Kharif, `B` = both.
- `prodType[]` stores a number: 1 = Urea, 2 = DAP, 3 = Potash.

## 7. Methods and algorithms used

### 7.1 Unit conversion (`toAcres`)

The chosen unit is converted into acres with fixed factors, so every later calculation uses one standard unit.

| Unit | Conversion to acres |
|---|---|
| Acre | x 1 |
| Kanal | / 8 |
| Marla | / 160 |
| Hectare | x 2.47105 |
| Square meters | / 4046.86 |

### 7.2 Linear search (`findCrop`, `findProduct`, login)

A `for` loop checks the records one by one from the start until the ID (or the name and phone) matches. It returns the index, or `-1` if nothing is found. We use this to find a record by ID, to reject **duplicate IDs** when adding, and to check the login.

### 7.3 Text search (`containsText`, `searchRecords`)

The user types a name or part of a name. Both the stored text and the typed text are converted to lower case (`toLowerText`), then a nested loop slides the typed text across the stored text and checks every position for a match. So searching for `urea` finds `SonaUrea`, and the search is **not case-sensitive**. The search looks in crop names and in product names, company names and fertilizer types.

### 7.4 Bubble sort (`buildSortedList`)

First the program collects the indexes of the products to show into `shownList[]`. It can collect all products, or only one type (urea, DAP or potash). Then **bubble sort** is applied on this array:

- the outer loop repeats the passes,
- the inner loop compares two neighbours and swaps them if they are in the wrong order.

The order is decided by price (`prodPrice[a] > prodPrice[b]`) or by name (`prodName[a] > prodName[b]`). The user chooses which one.

### 7.5 Rounding up the bags (`bagsNeeded`)

Fertilizer is sold in whole bags, so the quantity is divided by 50 and **rounded up**. The program divides to get whole bags, and if some kg are left over it adds one more bag. For example, 25 kg needs 1 bag, 75 kg needs 2 bags.

### 7.6 Deleting a record (`deleteCrop`, `deleteProduct`)

After the record is found, every record after it is **shifted one place to the left** with a loop, and the count is reduced by one. The program asks for confirmation (`1` = Yes, `0` = No) before deleting, so a record is not removed by mistake.

### 7.7 Date check (`validDate`, `isLeapYear`)

The date must be in `DD-MM-YYYY` format. The program checks the dashes and digits, then reads the day, month and year, and checks that the day is possible for that month. A small array holds the days of each month, and February gets 29 days in a leap year (divisible by 4, except century years not divisible by 400).

### 7.8 Application schedule

The first urea dose is given at sowing together with DAP and potash. The remaining urea doses are shown 30 days apart. The crop's `ureaSplits` value (for example 2 for wheat, 3 for rice) decides how many doses there are, and each dose is `total urea / number of doses`.

## 8. Graphics: how and why

The program is a **console application**. It has no windows or images. All the "graphics" are **coloured text and drawn boxes** in the console. The proposal said a graphical interface would be used only if permitted and feasible, so we kept the menu-driven console interface and made it clear and easy to read.

### Functions and libraries used

| Library / function | What it does | Why we use it |
|---|---|---|
| `<windows.h>` : `SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color)` | Changes the colour of the text printed after the call. It is wrapped in our function `setColor(int color)`. | Colours make menus, prompts, errors and success messages easy to tell apart. Without them everything looks the same and the user can miss an error message. |
| `<windows.h>` : `SetConsoleTitleA("...")` | Sets the title of the console window. | Shows the name of the program in the title bar. |
| `<cstdlib>` : `system("cls")` | Clears the console screen. It is called inside `newScreen()`. | Gives every screen a clean start, so old text does not pile up. |
| `<iomanip>` : `setw`, `left`, `right`, `fixed`, `setprecision` | Sets the width of a column, the alignment, and the number of decimal places. | Prints tables (crops, products, quantities) with neat aligned columns, and shows money without decimals and kg with two decimals. |

### Colours used

| Colour code | Colour | Used for |
|---|---|---|
| 15 | White | Normal text |
| 14 | Yellow | Questions / prompts and table headings |
| 11 | Light cyan | Banner, boxes, menu borders, information messages |
| 12 | Red | Error messages |
| 10 | Green | Success messages and the total cost |
| 8 | Grey | Separator lines and the "Press Enter" hint |

Every coloured message goes back to white (15) afterwards, so the next text is not coloured by mistake. The small helper functions `showError`, `showSuccess` and `showInfo` do this automatically.

### Screen layout

- `banner()` draws the title box at the top of every screen, using the characters `+`, `=`, `-` and `|`.
- `boxLine()` centres a line of text inside the box.
- `title()` prints a heading inside a box.
- `menuItem()` prints one numbered menu option such as `[1]  Register` with the number in yellow.
- `drawLine()` draws a separator line under table headings.

### Limitation

`windows.h` and `system("cls")` work only on **Windows**. That is why the program must be compiled on Windows (see section 13).

## 9. File handling

The program keeps its data in text files, so the data is still there after the program is closed.

| File | Format of one record | Written by |
|---|---|---|
| `crops.txt` | `id name season ureaPerAcre dapPerAcre potashPerAcre ureaSplits` (one line per crop) | `saveCrops()` |
| `products.txt` | `id name company type price` (one line per product) | `saveProducts()` |
| `users.txt` | the name on one line, the phone on the next line | `saveUsers()` |
| `history.txt` | the user name on one line, then `phone date acres crop urea dap potash cost` on the next line | `saveHistory()` |

- **Starting the program:** `loadAll()` loads `crops.txt` and `products.txt` if they exist. If they do not, `createDefaultCrops()` and `createDefaultProducts()` create the sample data and save it. `users.txt` is loaded if it exists.
- **Saving:** the files are saved right after every add, update or delete. `ofstream` rewrites a file completely. History is written with `ios::app`, so every new recommendation is **appended** and old ones are kept.
- **History per user:** `viewHistory()` reads the whole file and shows only the records whose name and phone match the logged-in user.
- **Names are one word** in `crops.txt` and `products.txt` because those files are read with `>>`, which stops at a space. User names are stored on their own line, so they can contain spaces.

## 10. Input validation

All input goes through small functions that keep asking until the value is correct.

| Check | Where | What happens |
|---|---|---|
| Whole number in a range | `readInt` | Letters, decimals such as `2.5`, or a number out of range show an error and ask again. |
| Positive number | `readAmount` | A letter, a negative number, or zero (where zero is not allowed) is rejected. |
| Empty name | `readLine` | Keeps asking until something is typed. |
| Phone number | `validPhone` | Must be exactly 11 digits. |
| Duplicate user | `registerUser` | The same name and phone cannot be registered twice. |
| Unknown crop / product ID | `newRecommendation`, `chooseProduct` | Shows an error and asks again. |
| Duplicate ID | `addCrop`, `addProduct` | Rejected with an error message. |
| Season mismatch | `newRecommendation` | A warning is shown and the user can stop or continue. |
| Area too large | `newRecommendation` | Areas above 100000 acres are rejected. |
| Date | `validDate` | Must be a real calendar date in `DD-MM-YYYY` format. |
| Login and admin attempts | `loginUser`, `adminLogin` | Only 3 attempts are allowed. |
| Delete | `deleteCrop`, `deleteProduct` | Asks "Are you sure?" before deleting. |
| Full lists | `addCrop`, `addProduct`, `registerUser` | A message is shown when the maximum (30 / 50 / 50) is reached. |

## 11. Testing

We tested the program with these cases. The values below are what the program shows.

| Test | Input | Result |
|---|---|---|
| Kanal conversion | 2 kanal | 0.250 acre |
| Marla conversion | 1 marla | 0.006 acre |
| Hectare conversion | 10 hectare | 24.710 acre |
| Quantity and bags | Wheat, 0.25 acre, loamy soil | Urea 25.00 kg, DAP 12.50 kg, Potash 6.25 kg, 1 bag each |
| Cost | SonaUrea + ZarkhezDAP + SOPPotash, 1 bag each | Rs 4400 + Rs 11800 + Rs 8000 = Rs 24200 |
| Large area | Maize, 24.71 acre, loamy soil | Urea 3706.57 kg (75 bags) |
| Soil factor | Wheat, 1 acre, sandy soil | Urea 110 kg (100 x 1.10) |
| Zero area | `0` | "Value must be greater than zero." |
| Negative area | `-5` | "Please enter a positive number." |
| Wrong type | `abc` | "Invalid input" and asks again |
| Huge area | `1e30` acres | "Area is too large." |
| Season mismatch | Wheat in Kharif | Warning, with a choice to continue or stop |
| Sort by price | Urea products | FatimaUrea (4350), SonaUrea (4400), EngroUrea (4500) |
| Sort by name | Urea products | EngroUrea, FatimaUrea, SonaUrea |
| Search | `urea` | Lists the three urea products |
| Wrong login | Wrong name or phone | "Attempts left" decreases from 2 to 0 |
| Bad date | `31-02-2026`, `29-02-2026` | "Invalid date!" |
| Leap year date | `29-02-2028` | Accepted |
| Duplicate ID | Add a crop with ID 1 | "Duplicate ID!" |
| Delete cancelled | Delete a crop, type `0` | "Delete cancelled." and the record stays |
| Delete confirmed | Delete a crop, type `1` | Record is removed |
| Persistence | Close and reopen the program | Users, history, crops and products are still there |

## 12. Limitations

- The crop and fertilizer amounts, prices and soil factors are **sample values** for demonstration. They should be checked against reliable agricultural sources (agriculture department guidelines or fertilizer company information) before real use. The program is a **guide, not a replacement for expert advice**.
- It runs only on **Windows**.
- Crop, product and company names must be a **single word**.
- Limits: 30 crops, 50 products, 50 users.
- Prices are fixed in the data files. There are no live market prices, weather data, GPS or satellite land measurement.
- The cost is always calculated for **whole bags**, so a very small piece of land still costs at least one bag per fertilizer.
- The admin password is stored in the code, which is acceptable for a course project but not for a real system.

## 13. How to run the project

### Requirements

- **Windows** (the program uses `windows.h` for colours and `system("cls")`, so it will not compile on Linux or macOS)
- One of these compilers:
  - Microsoft Visual Studio (any recent version with "Desktop development with C++"), or
  - MinGW `g++` (C++11 or newer)

### Option A - Visual Studio

1. Open Visual Studio and choose **Create a new project > Console App (C++)**.
2. Delete the default `.cpp` file, then right-click **Source Files > Add > Existing Item** and select `Crops_and_fertilizer_advisor.cpp`.
3. Press **Ctrl + F5** (Start Without Debugging).
4. The console window opens with the Main Menu.

> When the program is run from Visual Studio, the `.txt` data files are created in the project folder.

### Option B - Command line (g++)

Open a terminal in the folder that contains the `.cpp` file and run:

```
g++ Crops_and_fertilizer_advisor.cpp -o advisor.exe
advisor.exe
```

> In PowerShell, run it with `.\advisor.exe`.

> Always run the program from the same folder every time. The data files (`.txt`) are created and read in the current folder.

### First run

On the first run the program creates its data files by itself:

| File | What it stores | Created when |
|---|---|---|
| `crops.txt` | Crop records | First start (with 5 sample crops) |
| `products.txt` | Fertilizer products and prices | First start (with 7 sample products) |
| `users.txt` | Registered users | First registration |
| `history.txt` | Past recommendations | First saved recommendation |

To **reset everything** to the sample data, close the program and delete these `.txt` files.

## 14. Using the program

### Main menu

1. **Register** - enter your full name and an 11-digit phone number.
2. **User login** - log in with the same name and phone (3 attempts allowed).
3. **Admin login** - default password: `admin123` (3 attempts allowed).
4. **Exit**

### User menu

1. **New fertilizer recommendation**
   1. Enter the land area and choose the unit.
   2. Choose a crop by its ID.
   3. Choose the season (Rabi or Kharif). A warning is shown if the crop does not suit it.
   4. Choose the soil type (optional): sandy, loamy or clay.
   5. See the fertilizer quantity in kg and in 50 kg bags.
   6. Choose how to sort the products (by price or by name).
   7. Choose a product (company and price) for urea, DAP and potash.
   8. See the total cost and the application schedule.
   9. Enter today's date (DD-MM-YYYY). The result is then saved to history.
2. **View my history** - shows your saved recommendations.
3. **Search crops / fertilizers** - search by name.
4. **View all products (sorted)** - sort by price or name (bubble sort).
5. **Logout**

### Admin menu

View, add, update and delete **crops** and **products**.

- Duplicate IDs are rejected.
- Deleting a crop or a product asks for confirmation first (`1` = Yes, `0` = No).
- Crop, product and company names must be a **single word** (no spaces), for example `SonaUrea`.

### Unit conversion used

| Unit | Conversion to acres |
|---|---|
| Acre | x 1 |
| Kanal | / 8 |
| Marla | / 160 |
| Hectare | x 2.47105 |
| Square meters | / 4046.86 |

Soil adjustment: sandy soil adds 10% to the quantity, clay soil reduces it by 5%, loamy or skipped uses the normal quantity.

### Sample data

**Crops** (kg per acre of urea / DAP / potash and number of urea doses):

| Crop | Season | Urea | DAP | Potash | Urea doses |
|---|---|---|---|---|---|
| Wheat | Rabi | 100 | 50 | 25 | 2 |
| Rice | Kharif | 100 | 50 | 50 | 3 |
| Cotton | Kharif | 150 | 75 | 50 | 3 |
| Sugarcane | Both | 200 | 100 | 50 | 3 |
| Maize | Both | 150 | 100 | 50 | 2 |

**Products:** SonaUrea (FFC), EngroUrea (Engro), FatimaUrea (Fatima), ZarkhezDAP (Engro), FFCDAP (FFC), SOPPotash (Fatima), MOPPotash (Engro).

These are **sample values** for demonstration. The program is a guide and not a replacement for expert agricultural advice.

## 15. Troubleshooting

| Problem | Fix |
|---|---|
| `windows.h` not found | You are not on Windows. Run it on a Windows PC. |
| Old data keeps appearing | Delete `crops.txt`, `products.txt`, `users.txt` and `history.txt`, then start again. |
| Data is missing after restart | Run the program from the same folder each time. |
| Colours or screen clearing look wrong | Use a normal Windows console (Command Prompt or the Visual Studio console). |
