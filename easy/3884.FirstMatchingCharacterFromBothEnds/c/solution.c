int firstMatchingIndex(char* s) {
    int left = 0, right = strlen(s)-1;
    while(left <= right){
        if (s[left] == s[right]) return left;
        left++;right--;
    }
    return -1;
}