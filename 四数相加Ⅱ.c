//LeetCode    454.四数相加Ⅱ

//方法一：第三方库构建哈希后判断
typedef struct
{
    int num;
    int cnt;
    UT_hash_handle hh;
} HashEntry;
int fourSumCount(int* nums1, int nums1Size, int* nums2, int nums2Size, int* nums3, int nums3Size, int* nums4, int nums4Size) {
    HashEntry* map = NULL;
    HashEntry* tmp;
    //nums1[i] + nums2[j] = - nums3[k] - nums4[l]
    for (int i = 0; i < nums1Size; i++)
    {
        for (int j = 0; j < nums2Size; j++)
        {
            int t = nums1[i] + nums2[j];
            HASH_FIND_INT(map, &t, tmp);
            if (tmp == NULL)
            {
                tmp = malloc(sizeof(HashEntry));
                tmp->num = t;
                tmp->cnt = 1;
                HASH_ADD_INT(map, num, tmp);
            }
            else
                tmp->cnt++;
        }
    }
    int ans = 0;
    for (int i = 0; i < nums3Size; i++)
    {
        for (int j = 0; j < nums4Size; j++)
        {
            int t = -nums3[i] - nums4[j];
            HASH_FIND_INT(map, &t, tmp);
            if (tmp)
                ans += tmp->cnt;
        }
    }
    HashEntry* nxt;
    for (tmp = map; tmp != NULL; tmp = nxt)
    {
        nxt = tmp->hh.next;
        HASH_DEL(map, tmp);
        free(tmp);
    }
    return ans;
}
