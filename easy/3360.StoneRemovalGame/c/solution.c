
bool canAliceWin(int n) {
    bool flag = false;
    for (int i = 10; i > 0 && n >= i; i--)
        {n -= i;
    flag = !flag;}

    return flag;
}