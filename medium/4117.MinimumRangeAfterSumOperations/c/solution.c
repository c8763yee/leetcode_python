/* f(a,b,c,d) = {
    (b+c), b, c; d = a
    a, (a+b), c; d = b
    a, b, (a+b); d = c
*/ 

int min(int a, int b){
    return a<b?a:b;
}
int min3(int a, int b, int c){
    return min(a, min(c, b));
}
int max(int a, int b){
    return a>b?a:b;
}
int max3(int a, int b, int c){
    return max(a, max(c, b));
}


int minRange(int a, int b, int c) {
    int max_val, min_val, diff = 0;
    int max_idx, min_idx;
    int arr[3] = {a, b, c};
    while (1){
        max_val = 0; min_val = INT_MAX;
        for (int i=0;i<3;i++){
            if (arr[i] < min_val) {min_val = arr[i]; min_idx = i;}
            if (arr[i] > max_val) {max_val = arr[i]; max_idx = i;}
        }
        diff = max_val - min_val;
        if (max_idx == min_idx || diff <= arr[3-max_idx-min_idx]) break;
        arr[max_idx] = arr[3-max_idx-min_idx] + arr[min_idx];
    }
    return diff;
}