# Virtual Stock Portfolio Tracker (C Language)

A menu-driven console application written in standard C. It demonstrates structures,
arrays, functions, file handling, input validation, and basic portfolio calculations.

## Features
- Record virtual stock purchases and sales
- View stock holdings and average purchase cost
- Calculate portfolio value and unrealized profit/loss
- Update a holding's simulated current price
- View transaction history
- Save and load data using text files

## Requirements
- GCC compiler (or another C compiler)
- Windows, macOS, or Linux

## Compile and run

### Windows (MinGW GCC)
Open Command Prompt in this folder:
```bash
gcc main.c -o portfolio.exe
portfolio.exe
```

### Linux / macOS
```bash
gcc -std=c99 -Wall -Wextra main.c -o portfolio
./portfolio
```

### Code::Blocks
1. Open Code::Blocks.
2. Choose **File > New > Project > Console application**.
3. Select **C** as the language.
4. Add or replace the generated source with `main.c`.
5. Build and Run.

## How to use
1. Choose option `1` to record a virtual buy.
2. Enter a stock symbol, company name (use underscores instead of spaces),
   quantity, and simulated purchase price.
3. Choose option `4` to update the simulated current price when you want to
   model a market price change.
4. Choose option `3` to see holdings, portfolio value, and unrealized P/L.
5. Choose option `2` to record a virtual sale.
6. Choose option `5` to view transactions.
7. Choose option `0` to save and exit.

## Data files
The program creates these files in the same directory when data is saved:
- `stocks.txt` — current holdings
- `transactions.txt` — transaction history

Keep these files in the same folder as the executable to retain your data.

## Limitations
- This is a learning/demo project, not a real brokerage application.
- Prices are entered manually and are not live market quotes.
- It does not connect to an exchange or execute real trades.
- Company names should be entered without spaces; use underscores instead.
- It is a single-user local console application.
