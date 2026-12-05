int minChanges(char* s) {
    int ret = 0;
    for(int i=0;s[i];i+=2){
        ret += i[s]^s[i+1];
    }
    return ret;
}