//LeetCode    49.字母异位词分组

//方法一：双排序(排序字母加分组)
typedef struct {
    char* str;
    char key[101];
}StrNode;
int cmp1(const void* a, const void* b)
{
    return *(char*)a - *(char*)b;
}
int cmp2(const void* a, const void* b)
{
    StrNode* x = (StrNode*)a;
    StrNode* y = (StrNode*)b;
    return strcmp(x->key, y->key);
}
char*** groupAnagrams(char** strs, int strsSize, int* returnSize, int** returnColumnSizes) {
    //创建映射数组对应原字符串
    StrNode nodes[strsSize];
    //排序strs内每个字符串的字母
    for (int i = 0; i < strsSize; i++)
    {
        nodes[i].str = strs[i];
        strcpy(nodes[i].key, strs[i]);
        qsort(nodes[i].key, strlen(strs[i]), sizeof(char), cmp1);
    }
    //排序strs使字母异位词分组
    qsort(nodes, strsSize, sizeof(StrNode), cmp2);
    char*** ans = malloc(sizeof(char**) * strsSize);
    *returnColumnSizes = malloc(sizeof(char**) * strsSize);
    //cnt记录组数，start和end统计每组的长度
    int cnt = 0;
    for (int start = 0; start < strsSize;)
    {
        int end = start + 1;
        while (end < strsSize && strcmp(nodes[start].key, nodes[end].key) == 0)
        {
            end++;
        }
        int len = end - start;
        ans[cnt] = malloc(sizeof(char*) * len);
        for (int i = 0; i < len; i++)
        {
            ans[cnt][i] = nodes[start + i].str;
        }
        (*returnColumnSizes)[cnt++] = len;
        start = end;
    }
    *returnSize = cnt;
    return ans;
}
