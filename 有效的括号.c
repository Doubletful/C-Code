//LeetCode    20.有效的括号

//方法一：数组转换括号
bool isValid(char* s) {
    char map[128] = {0};
    map['('] = ')';
    map['['] = ']';
    map['{'] = '}';
    int top = 0;
    for (int i = 0; s[i]; i++)
    {
        char c = s[i];
        if (map[c])
            s[top++] = c;
        else if (top == 0 || map[s[--top]] != c)
            return false;
    }
    return top == 0;
}

//方法二：分支转换括号
bool isValid(char* s) {
    int top = 0;
    for (int i = 0; s[i]; i++)
    {
        char c = s[i];
        if (c == '(')
            s[top++] = ')';
        else if (c == '[')
            s[top++] = ']';
        else if (c == '{')
            s[top++] = '}';
        else if (top == 0 || s[--top] != c)
            return false;
    }
    return top == 0;
}
