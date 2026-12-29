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
    StrNode nodes[strsSize];
    for (int i = 0; i < strsSize; i++)
    {
        nodes[i].str = strs[i];
        strcpy(nodes[i].key, strs[i]);
        qsort(nodes[i].key, strlen(strs[i]), sizeof(char), cmp1);
    }
    qsort(nodes, strsSize, sizeof(StrNode), cmp2);
    *returnColumnSizes = calloc(strsSize, sizeof(int));
    int cnt = 0;
    for (int i = 0; i < strsSize; i++)
    {
        if (i == 0 || strcmp(nodes[i].key, nodes[i - 1].key))
            cnt++;
        (*returnColumnSizes)[cnt - 1]++;
    }
    int k = 0;
    char*** ans = malloc(sizeof(char**) * cnt);
    for (int i = 0; i < cnt; i++)
    {
        int len = (*returnColumnSizes)[i];
        char** group = malloc(sizeof(char*) * len);
        for (int j = 0; j < len; j++)
        {
            group[j] = nodes[k++].str;
        }
        ans[i] = group;
    }
    *returnSize = cnt;
    return ans;
}
