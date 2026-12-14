//LeetCode    383.赎金信

//方法一：哈希表判断
bool canConstruct(char* ransomNote, char* magazine) {
    int hash[26] = {0};
    for (int i = 0; magazine[i]; i++)
    {
        hash[magazine[i] - 'a']++;
    }
    for (int i = 0; ransomNote[i]; i++)
    {
        if (hash[ransomNote[i] - 'a']-- == 0)
            return false;
    }
    return true;
}
