#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(int argc, char *argv[])
{

    if (argc != 10) {
        printf("Usage: %s <total> <bist_price>\n", argv[0]);
        return 1;
    }

    double amount = atof(argv[1]);
    double bist   = atof(argv[2]);
    double nyse   = atof(argv[3]);
    double db1    = atof(argv[4]);
    double usdtry = atof(argv[5]);
    double eurtry = atof(argv[6]);
    double bistp  = atof(argv[7]);
    double nysep  = atof(argv[8]);
    double db1p   = atof(argv[9]);

        if (amount <= 0) {
        printf("Error: Total must be a positive number\n");
        return 2;
    }

    if (bist <= 0 || nyse <= 0 || db1 <= 0) {
        printf("Error: prices must be positive\n");
        return 2;
    }

    if (usdtry <= 0 || eurtry <= 0) {
        printf("Error: exchange rates must be positive\n");
        return 2;
    }

    if (bistp < 0 || bistp >= 100 || nysep < 0 || nysep >= 100 || db1p < 0 || db1p >= 100) {
        printf("Error: fees must be between 0 and 100\n");
        return 2;
    }

    printf("Total: %.2f\n", amount);

    printf("BIST price: %.2f\n", bist);

    printf("NYSE price: %.2f\n", nyse);
    
    printf("DB1  price: %.2f\n", db1);
    
    printf("USD/TRY conversion: %.2f\n", usdtry);
    
    printf("EUR/TRY conversion: %.2f\n", eurtry);

    printf("BIST Fee: %.2f\n", bistp);

    printf("NYSE Fee: %.2f\n", nysep);

    printf("DB1 Fee: %.2f\n", db1p);

    double bist_tl = bist;
    double nyse_tl = nyse * usdtry;
    double db1_tl  = db1 * eurtry;

    printf("BIST price in TL: %.2f\n", bist_tl);
    printf("NYSE price in TL: %.2f\n", nyse_tl);
    printf("DB1 price in TL: %.2f\n", db1_tl);

    //Cheapest Calculations and variables for our code
    double cheapest_price = bist_tl;
    const char *cheapest_name = "BIST";
    double cheapest_fee = bistp;

    if (nyse_tl < cheapest_price) {
        cheapest_price = nyse_tl;
        cheapest_name = "NYSE";
        cheapest_fee = nysep;
    }
    if (db1_tl < cheapest_price) {
        cheapest_price = db1_tl;
        cheapest_name = "DB1";
        cheapest_fee = db1p;
    }
    // ________________________________________________________
    
    // Expensive Calculations and variables for our code
    double expensive_price = bist_tl;
    const char *expensive_name = "BIST";
    double expensive_fee = bistp;

    if (nyse_tl > expensive_price) {
        expensive_price = nyse_tl;
        expensive_name = "NYSE";
        expensive_fee = nysep;
    }
    if (db1_tl > expensive_price) {
        expensive_price = db1_tl;
        expensive_name = "DB1";
        expensive_fee = db1p;
    }
    // ________________________________________________________

    printf("Buy on: %s (%.2f TL)\n", cheapest_name, cheapest_price);
    printf("Sell on: %s (%.2f TL)\n", expensive_name, expensive_price);
    
    double cost_per_share = cheapest_price * (1 + cheapest_fee / 100);
    double shares = floor(amount / cost_per_share);

    double spent = shares * cost_per_share;
    double leftover = amount - spent;

    printf("Shares bought: %.0f\n", shares);
    printf("Money  spent: %.2f\n", spent);
    printf("Amount remaining: %.2f\n", leftover);

    double revenue = shares * expensive_price;
    double after_fee = revenue * (1 - expensive_fee / 100);
    double final_amount = after_fee + leftover;
    double profit = final_amount - amount;


    printf("Revenue: (%.2f TL)\n", revenue);
    printf("After fee: (%.2f TL)\n", after_fee);
    printf("Final Amount: (%.2f TL)\n" , final_amount);
    printf("Profit: (%.2f TL)\n", profit);

        if (profit > 0) {
        printf("ARBITRAGE OPPORTUNITY");
    } else {
        printf("NO ARBITRAGE");
    }

    return 0;
}