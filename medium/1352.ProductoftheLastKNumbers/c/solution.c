typedef struct {
    int product[40001];
    size_t size;
} ProductOfNumbers;

ProductOfNumbers* productOfNumbersCreate() {
    ProductOfNumbers* product =
        (ProductOfNumbers*)calloc(1, sizeof(ProductOfNumbers));

    product->size = 0;
    product->product[0] = 1;
    return product;
}

void productOfNumbersAdd(ProductOfNumbers* obj, int num) {
    if (num == 0) {
        obj->size = 0;
    } else {
        obj->product[obj->size + 1] = obj->product[obj->size] * num;
        obj->size++;
    }
}

int productOfNumbersGetProduct(ProductOfNumbers* obj, int k) {
    if (k > obj->size) {
        return 0;
    }
    return obj->product[obj->size] / obj->product[obj->size - k];
}

void productOfNumbersFree(ProductOfNumbers* obj) { free(obj); }

/**
 * Your ProductOfNumbers struct will be instantiated and called as such:
 * ProductOfNumbers* obj = productOfNumbersCreate();
 * productOfNumbersAdd(obj, num);

 * int param_2 = productOfNumbersGetProduct(obj, k);

 * productOfNumbersFree(obj);
*/