#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_TRANSACTIONS 500
#define NAME_LEN 50
#define SYMBOL_LEN 15
#define STOCK_FILE "stocks.txt"
#define TRANSACTION_FILE "transactions.txt"

typedef struct {
    char symbol[SYMBOL_LEN];
    char name[NAME_LEN];
    double quantity;
    double averagePrice;
    double currentPrice;
} Stock;

typedef struct {
    char type[10];
    char symbol[SYMBOL_LEN];
    double quantity;
    double price;
} Transaction;

Stock stocks[MAX_STOCKS];
Transaction transactions[MAX_TRANSACTIONS];
int stockCount = 0;
int transactionCount = 0;

void clearInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

void saveData(void) {
    FILE *fp = fopen(STOCK_FILE, "w");
    int i;
    if (fp == NULL) {
        printf("Warning: could not save stock data.\n");
        return;
    }
    for (i = 0; i < stockCount; i++) {
        fprintf(fp, "%s|%s|%.4f|%.4f|%.4f\n",
                stocks[i].symbol, stocks[i].name, stocks[i].quantity,
                stocks[i].averagePrice, stocks[i].currentPrice);
    }
    fclose(fp);

    fp = fopen(TRANSACTION_FILE, "w");
    if (fp == NULL) {
        printf("Warning: could not save transaction history.\n");
        return;
    }
    for (i = 0; i < transactionCount; i++) {
        fprintf(fp, "%s|%s|%.4f|%.4f\n",
                transactions[i].type, transactions[i].symbol,
                transactions[i].quantity, transactions[i].price);
    }
    fclose(fp);
}

void loadData(void) {
    FILE *fp;
    char line[256];

    fp = fopen(STOCK_FILE, "r");
    if (fp != NULL) {
        while (fgets(line, sizeof(line), fp) && stockCount < MAX_STOCKS) {
            Stock s;
            if (sscanf(line, "%14[^|]|%49[^|]|%lf|%lf|%lf",
                       s.symbol, s.name, &s.quantity,
                       &s.averagePrice, &s.currentPrice) == 5) {
                stocks[stockCount++] = s;
            }
        }
        fclose(fp);
    }

    fp = fopen(TRANSACTION_FILE, "r");
    if (fp != NULL) {
        while (fgets(line, sizeof(line), fp) &&
               transactionCount < MAX_TRANSACTIONS) {
            Transaction t;
            if (sscanf(line, "%9[^|]|%14[^|]|%lf|%lf",
                       t.type, t.symbol, &t.quantity, &t.price) == 4) {
                transactions[transactionCount++] = t;
            }
        }
        fclose(fp);
    }
}

int findStock(const char *symbol) {
    int i;
    for (i = 0; i < stockCount; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) return i;
    }
    return -1;
}

void addTransaction(const char *type, const char *symbol,
                    double quantity, double price) {
    if (transactionCount >= MAX_TRANSACTIONS) {
        printf("Transaction history is full.\n");
        return;
    }
    snprintf(transactions[transactionCount].type, 10, "%s", type);
    snprintf(transactions[transactionCount].symbol, SYMBOL_LEN, "%s", symbol);
    transactions[transactionCount].quantity = quantity;
    transactions[transactionCount].price = price;
    transactionCount++;
}

void buyStock(void) {
    char symbol[SYMBOL_LEN], name[NAME_LEN];
    double quantity, price;
    int index;

    if (stockCount >= MAX_STOCKS) {
        printf("Portfolio is full.\n");
        return;
    }

    printf("Enter stock symbol (e.g. TCS, INFY, AAPL): ");
    scanf("%14s", symbol);
    index = findStock(symbol);

    if (index == -1) {
        printf("Enter company name (no spaces; use underscores): ");
        scanf("%49s", name);
    }

    printf("Enter quantity to buy: ");
    if (scanf("%lf", &quantity) != 1 || quantity <= 0) {
        printf("Invalid quantity.\n");
        clearInput();
        return;
    }

    printf("Enter simulated purchase price per share: ");
    if (scanf("%lf", &price) != 1 || price <= 0) {
        printf("Invalid price.\n");
        clearInput();
        return;
    }

    if (index == -1) {
        index = stockCount++;
        snprintf(stocks[index].symbol, SYMBOL_LEN, "%s", symbol);
        snprintf(stocks[index].name, NAME_LEN, "%s", name);
        stocks[index].quantity = 0;
        stocks[index].averagePrice = 0;
        stocks[index].currentPrice = price;
    }

    {
        double oldCost = stocks[index].quantity * stocks[index].averagePrice;
        double newCost = quantity * price;
        stocks[index].quantity += quantity;
        stocks[index].averagePrice =
            (oldCost + newCost) / stocks[index].quantity;
        stocks[index].currentPrice = price;
    }

    addTransaction("BUY", symbol, quantity, price);
    saveData();
    printf("Stock purchase recorded successfully (virtual transaction).\n");
}

void sellStock(void) {
    char symbol[SYMBOL_LEN];
    double quantity, price;
    int index;

    printf("Enter stock symbol to sell: ");
    scanf("%14s", symbol);
    index = findStock(symbol);

    if (index == -1 || stocks[index].quantity <= 0) {
        printf("Stock not found in your portfolio.\n");
        return;
    }

    printf("Available quantity: %.4f\n", stocks[index].quantity);
    printf("Enter quantity to sell: ");
    if (scanf("%lf", &quantity) != 1 || quantity <= 0 ||
        quantity > stocks[index].quantity) {
        printf("Invalid quantity.\n");
        clearInput();
        return;
    }

    printf("Enter simulated selling price per share: ");
    if (scanf("%lf", &price) != 1 || price <= 0) {
        printf("Invalid price.\n");
        clearInput();
        return;
    }

    stocks[index].quantity -= quantity;
    stocks[index].currentPrice = price;
    addTransaction("SELL", symbol, quantity, price);
    saveData();
    printf("Stock sale recorded successfully (virtual transaction).\n");
}

void displayPortfolio(void) {
    int i, found = 0;
    double totalValue = 0, totalCost = 0;

    printf("\n================ YOUR PORTFOLIO ================\n");
    printf("%-12s %-20s %10s %12s %12s %12s\n",
           "SYMBOL", "COMPANY", "QUANTITY", "AVG COST", "PRICE", "VALUE");
    printf("--------------------------------------------------------------------------\n");

    for (i = 0; i < stockCount; i++) {
        double value, cost;
        if (stocks[i].quantity <= 0) continue;
        found = 1;
        value = stocks[i].quantity * stocks[i].currentPrice;
        cost = stocks[i].quantity * stocks[i].averagePrice;
        totalValue += value;
        totalCost += cost;
        printf("%-12s %-20s %10.2f %12.2f %12.2f %12.2f\n",
               stocks[i].symbol, stocks[i].name, stocks[i].quantity,
               stocks[i].averagePrice, stocks[i].currentPrice, value);
    }

    if (!found) printf("Your portfolio is empty. Buy a stock to get started.\n");
    printf("--------------------------------------------------------------------------\n");
    printf("Total invested value (cost basis): %.2f\n", totalCost);
    printf("Current portfolio value:           %.2f\n", totalValue);
    printf("Unrealized profit/loss:             %.2f\n", totalValue - totalCost);
}

void updatePrice(void) {
    char symbol[SYMBOL_LEN];
    double price;
    int index;

    printf("Enter stock symbol: ");
    scanf("%14s", symbol);
    index = findStock(symbol);
    if (index == -1) {
        printf("Stock not found.\n");
        return;
    }
    printf("Enter new simulated current price: ");
    if (scanf("%lf", &price) != 1 || price <= 0) {
        printf("Invalid price.\n");
        clearInput();
        return;
    }
    stocks[index].currentPrice = price;
    saveData();
    printf("Demo price updated. Portfolio value has been recalculated.\n");
}

void transactionHistory(void) {
    int i;
    printf("\n=============== TRANSACTION HISTORY ===============\n");
    if (transactionCount == 0) {
        printf("No transactions recorded yet.\n");
        return;
    }
    printf("%-8s %-14s %12s %14s\n", "TYPE", "SYMBOL", "QUANTITY", "PRICE");
    printf("---------------------------------------------------\n");
    for (i = 0; i < transactionCount; i++) {
        printf("%-8s %-14s %12.4f %14.2f\n",
               transactions[i].type, transactions[i].symbol,
               transactions[i].quantity, transactions[i].price);
    }
}

void showMenu(void) {
    printf("\n===============================================\n");
    printf("       VIRTUAL STOCK PORTFOLIO TRACKER\n");
    printf("===============================================\n");
    printf("1. Buy stock (virtual)\n");
    printf("2. Sell stock (virtual)\n");
    printf("3. View portfolio\n");
    printf("4. Update simulated stock price\n");
    printf("5. View transaction history\n");
    printf("6. Save data\n");
    printf("0. Exit\n");
    printf("-----------------------------------------------\n");
    printf("Enter your choice: ");
}

int main(void) {
    int choice;
    loadData();
    printf("Welcome to Virtual Stock Portfolio Tracker!\n");
    printf("Note: This is a paper-trading project using prices you enter.\n");

    do {
        showMenu();
        if (scanf("%d", &choice) != 1) {
            printf("Please enter a valid menu number.\n");
            clearInput();
            continue;
        }

        switch (choice) {
            case 1: buyStock(); break;
            case 2: sellStock(); break;
            case 3: displayPortfolio(); break;
            case 4: updatePrice(); break;
            case 5: transactionHistory(); break;
            case 6: saveData(); printf("Data saved.\n"); break;
            case 0: saveData(); printf("Data saved. Goodbye!\n"); break;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}
