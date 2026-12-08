int minimumBuckets(char* hamsters) {
    int minimum = 0, n = strlen(hamsters);
    for (int i = 0; i < n; i++) {
        if (hamsters[i] != 'H')  continue;
        if (i + 1 < n && hamsters[i + 1] == '.') {minimum++;i+=2;}
        else if (i && hamsters[i - 1] == '.') minimum++;
        else return -1;
    }
    return minimum;
}