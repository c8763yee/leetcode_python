int candyDistribution(int numAdults, int numChildren) {
    int count = 0;
    while (numAdults || numChildren) {
        int size_child = 8;
        if (numAdults < 4) {
            size_child += 4 - numAdults;
            numAdults = 0;
        } else {
            numAdults -= 4;
        }

        if (numChildren < size_child)
            break;
        numChildren -= size_child;
        count++;
    }
    return count * 5;
}