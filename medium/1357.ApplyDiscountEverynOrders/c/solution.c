

typedef struct {
    int prices[201];
    int discount, amount, customer;
} Cashier;

Cashier* cashierCreate(int n, int discount, int* products, int productsSize,
                       int* prices, int pricesSize) {
    Cashier* cashier = calloc(1, sizeof(Cashier));
    for (int i = 0; i < productsSize; i++) {
        cashier->prices[products[i]] = prices[i];
    }
    cashier->discount = discount;
    cashier->amount = n;
    cashier->customer = 0;
    return cashier;
}

double cashierGetBill(Cashier* cashier, int* product, int productSize, int* amount,
                      int amountSize) {
    double bill = 0;
    cashier->customer = (cashier->customer + 1) % cashier->amount;
    for (int i = 0; i < productSize; i++)
        bill += cashier->prices[product[i]] * amount[i];

    if (cashier->customer == 0)
        bill *= (100 - cashier->discount) / 100.0;

    return bill;
}

void cashierFree(Cashier* obj) { free(obj); }

/**
 * Your Cashier struct will be instantiated and called as such:
 * Cashier* obj = cashierCreate(n, discount, products, productsSize, prices,
 pricesSize);
 * double param_1 = cashierGetBill(obj, product, productSize, amount,
 amountSize);

 * cashierFree(obj);
*/