int minimumAverageDifference(int* nums, int n) {
    long long total = 0;
    for (int i = 0; i < n; i++) {
        total += nums[i];
    }

    long long prefix = 0;
    long long minDiff = LLONG_MAX;
    int minIndex = 0;

    for (int i = 0; i < n; i++) {
        prefix += nums[i];

        long long leftAvg = prefix / (i + 1);
        long long rightAvg = (i == n - 1) ? 0 : (total - prefix) / (n - i - 1);
        long long diff = leftAvg >= rightAvg
                             ? leftAvg - rightAvg
                             : rightAvg - leftAvg;

        if (diff < minDiff) {
            minDiff = diff;
            minIndex = i;
        }
    }

    return minIndex;
}