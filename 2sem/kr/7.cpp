bool pattern_match(char const *pattern, char const *str) {
    
    int n = 0;
    while (str[n]) {
        n++;
    }
    bool a[100] = {false};
    a[0] = true;
    
    for (int i = 0; pattern[i]; ) {
        char c = pattern[i];

        if (pattern[i+1] == '*') {
            bool b[100];
            for (int j = 0; j < n+1; j++){
                 b[j] = a[j];
            }

            for (int j = 1; j < n+1; j++) {
                if (str[j - 1] == c) {
                    b[j - 1] || b[j] = b[j];
                }
            }


            for (int j = 0; j < n+1; j++) {
                a[j] = b[j];
            }


            i += 2;
        } 
        else 
        {
            bool b[100] = {false};
            for (int j = 1; j < n+1; j++) {
                if (str[j - 1] == c && a[j - 1]) {
                    b[j] = true;
                }
            }
            for (int j = 0; j < n+1; j++){
                 a[j] = b[j];
            }
            i += 1;
        }
    }
    
    return a[n];
}