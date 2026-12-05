static const int abs_bl(char n) { return ((n >> 7)+n) ^ (n >> 7); }

char* resultingString(char* s) {
    char* stack = malloc(strlen(s) + 1);
    stack[0] = s[0];
    size_t idx = 1;
    for (size_t i = 1; s[i] != '\0'; i++) {
        if (idx) {
            int diff = abs_bl(stack[idx - 1] - s[i]);
            if (diff == 1 || diff == 25) {
                idx--;
                continue;
            }
        }
        stack[idx++] = s[i];
    }
    stack[idx] = '\0';

    return stack;
}