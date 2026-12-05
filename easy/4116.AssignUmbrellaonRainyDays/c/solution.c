/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
char** assignUmbrella(int* rain, int rainSize, int* returnSize) {
    char** ret = malloc(sizeof(char*) * rainSize);
    memset(ret, 0, sizeof(char*) * rainSize);
    int alice = 0, bob = 0;
    for (int i = 0; i < rainSize; i++) {
        if (i + 1 < rainSize && rain[i] == rain[1 + i] && rain[i] == 1) {
            ret[i] = alice <= bob ? "Alice" : "Bob";
            alice += ret[i] == "Alice";
            bob += ret[i] == "Bob";
        } else if (rain[i] == 1) {
            ret[i] = "Bob";
            bob++;
        }else{
            ret[i] = "None";
        }
    }
    *returnSize = rainSize;
    return ret;
}