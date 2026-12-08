//LeetCode    1.两数之和

//方法一：暴力查找
int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    int* ans = malloc(sizeof(int) * 2);
    *returnSize = 2;
    for (int i = 0; i < numsSize; i++)
    {
        for (int j = i + 1; j < numsSize; j++)
        {
            if (nums[i] + nums[j] == target)
            {
                ans[0] = i;
                ans[1] = j;
                break;
            }
        }
    }
    return ans;
}

//方法二：第三方库构建哈希后查找
typedef struct {
    int num; //key
    int idx; //value
    UT_hash_handle hh; //uthash库内部使用，必须存在
} HashEntry;
int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    int* ans = malloc(sizeof(int) * 2);
    *returnSize = 2;
    HashEntry* map = NULL; //初始化哈希
    HashEntry* e;
    for (int j = 0; j < numsSize; j++)
    {
        int t = target - nums[j];
        HASH_FIND_INT(map, &t, e); //查找答案
        if (e) //存在即赋值
        {
            ans[0] = e->idx;
            ans[1] = j;
            break;
        }
        HASH_FIND_INT(map, &nums[j], e); //判断重复
        if (e == NULL) //不重复入表
        {
            e = malloc(sizeof(HashEntry));
            e->num = nums[j];
            e->idx = j;
            HASH_ADD_INT(map, num, e); //num是结构体字段，不是变量
        }
    }
    HashEntry* nxt;
    for (e = map; e != NULL; e = nxt) //销毁哈希
    {
        nxt = e->hh.next;
        HASH_DEL(map, e); //解除指针关联
        free(e);
    }
    return ans;
}
