# Smart Crop & Fertilizer Advisor

A menu-driven C++ console program that helps farmers and small landowners find out **how much fertilizer** their land needs and **which products** to buy.

The user enters the land size in a unit they know (acre, kanal, marla, hectare or square meters) and chooses a crop. The program converts the area, calculates the quantity of urea, DAP and potash, suggests products and companies, estimates the cost, and shows an application schedule.

**Course:** CS1002 - Programming Fundamentals (BS-SE-1B), FAST NUCES, Lahore
**Group members:** Taha Awan (26L-3097), Abubakar (26L-3071)
**Instructor:** Anosha Khan | **TA:** Muaaz Imran

---

## 1. Requirements

- **Windows** (the program uses `windows.h` for colours and `system("cls")`, so it will not compile on Linux or macOS)
- One of these compilers:
  - Microsoft Visual Studio (any recent version with "Desktop development with C++"), or
  - MinGW `g++` (C++11 or newer)

## 2. How to run

### Option A - Visual Studio

1. Open Visual Studio and choose **Create a new project > Console App (C++)**.
2. Delete the default `.cpp` file, then right-click **Source Files > Add > Existing Item** and select `Crops_and_fertilizer_advisor.cpp`.
3. Press **Ctrl + F5** (Start Without Debugging).
4. The console window opens with the Main Menu.

### Option B - Command line (g++)

Open a terminal in the folder that contains the `.cpp` file and run:

```
g++ Crops_and_fertilizer_advisor.cpp -o advisor.exe
advisor.exe
```

> Always run the program from the same folder every time. The data files (`.txt`) are created and read in the current folder.

## 3. First run

On the first run the program creates its data files by itself:

| File | What it stores | Created when |
|---|---|---|
| `crops.txt` | Crop records | First start (with 5 sample crops) |
| `products.txt` | Fertilizer products and prices | First start (with 7 sample products) |
| `users.txt` | Registered users | First registration |
| `history.txt` | Past recommendations | First saved recommendation |

To **reset everything** to the sample data, close the program and delete these `.txt` files.

## 4. Using the program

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
   6. Choose a product (company and price) for urea, DAP and potash.
   7. See the total cost and the application schedule. The result is saved to history.
2. **View my history** - shows your saved recommendations.
3. **Search crops / fertilizers** - search by name.
4. **View all products (sorted)** - sort by price or name (bubble sort).
5. **Logout**

### Admin menu

View, add, update and delete **crops** and **products**. Duplicate IDs are rejected.

## 5. Unit conversion used

| Unit | Conversion to acres |
|---|---|
| Acre | x 1 |
| Kanal | / 8 |
| Marla | / 160 |
| Hectare | x 2.47105 |
| Square meters | / 4046.86 |

Soil adjustment: sandy soil adds 10% to the quantity, clay soil reduces it by 5%, loamy or skipped uses the normal quantity.

## 6. Sample data

**Crops** (kg per acre): Wheat (Rabi), Rice (Kharif), Cotton (Kharif), Sugarcane (both seasons), Maize (both seasons).

**Products:** SonaUrea (FFC), EngroUrea (Engro), FatimaUrea (Fatima), ZarkhezDAP (Engro), FFCDAP (FFC), SOPPotash (Fatima), MOPPotash (Engro).

These are **sample values** for demonstration. The program is a guide and not a replacement for expert agricultural advice.

## 7. Limits

- Up to 30 crops, 50 products and 50 users.
- Input is validated: empty values, zero or negative area, unknown crop or unit and wrong input types show an error message.

## 8. Troubleshooting

| Problem | Fix |
|---|---|
| `windows.h` not found | You are not on Windows. Run it on a Windows PC. |
| Old data keeps appearing | Delete `crops.txt`, `products.txt`, `users.txt` and `history.txt`, then start again. |
| Data is missing after restart | Run the program from the same folder each time. |
| Colours or screen clearing look wrong | Use a normal Windows console (Command Prompt or the Visual Studio console). |
