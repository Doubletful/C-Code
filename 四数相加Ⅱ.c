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
            if (tmp)
                tmp->cnt++;
            else
            {
                tmp = malloc(sizeof(HashEntry));
                tmp->num = t;
                tmp->cnt = 1;
                HASH_ADD_INT(map, num, tmp);
            }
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

//方法二：手动构建哈希后判断
typedef struct HashNode
{
    int key;
    int val;
    struct HashNode* next;
}HashNode;
typedef struct
{
    HashNode* bucket[4000];
}Hash;
int HashFunction(int key)
{
    int idx = key % 4000;
    return idx < 0 ? idx + 4000 : idx;
}
void insert(Hash* h, int key)
{
    int idx = HashFunction(key);
    HashNode* cur = h->bucket[idx];
    while (cur)
    {
        if (cur->key == key)
        {
            cur->val++;
            return;
        }
        cur = cur->next;
    }
    cur = malloc(sizeof(HashNode));
    cur->key = key;
    cur->val = 1;
    cur->next = h->bucket[idx];
    h->bucket[idx] = cur;
}
int search(Hash* h, int key)
{
    int idx = HashFunction(key);
    HashNode* cur = h->bucket[idx];
    while (cur)
    {
        if (cur->key == key)
            return cur->val;
        cur = cur->next;
    }
    return 0;
}
int fourSumCount(int* nums1, int nums1Size, int* nums2, int nums2Size, int* nums3, int nums3Size, int* nums4, int nums4Size) {
    Hash h;
    memset(&h, 0, sizeof(h));
    for (int i = 0; i <nums1Size; i++)
    {
        for (int j = 0; j < nums2Size; j++)
        {
            insert(&h, nums1[i] + nums2[j]);
        }
    }
    int ans = 0;
    for (int i = 0; i < nums3Size; i++)
    {
        for (int j = 0; j < nums4Size; j++)
        {
            ans += search(&h, -nums3[i] - nums4[j]);
        }
    }
    return ans;
}
