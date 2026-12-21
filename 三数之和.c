//LeetCode    15.三数之和

//方法一二共用函数
int cmp(const void* p1, const void* p2)
{
    return *(int*)p1 - *(int*)p2;
}

//方法一：排序加双指针(for循环内层去重)
int** threeSum(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    qsort(nums, numsSize, sizeof(int), cmp);
    int** ans = malloc(sizeof(int*) * numsSize * numsSize);
    *returnColumnSizes = malloc(sizeof(int) * numsSize * numsSize);
    int idx = 0;
    for (int i = 0; i < numsSize - 2; i++)
    {
        if (i > 0 && nums[i] == nums[i - 1]) continue; //过滤重复的情况(i相同时，这次集合是上一次集合的子集)
        if (nums[i] + nums[i + 1] + nums[i + 2] > 0) break; //剪枝
        if (nums[i] + nums[numsSize - 1] + nums[numsSize - 2] < 0) continue; //剪枝
        int j = i + 1, k = numsSize - 1;
        while (j < k)
        {
            int sum = nums[i] + nums[j] + nums[k];
            if (sum > 0)
                k--;
            else if (sum < 0)
                j++;
            else
            {
                int* tuple = malloc(sizeof(int) * 3);
                tuple[0] = nums[i];
                tuple[1] = nums[j];
                tuple[2] = nums[k];
                ans[idx] = tuple;
                (*returnColumnSizes)[idx++] = 3;
                for (j++; j < k && nums[j] == nums[j - 1]; j++); //过滤重复l
                for (k--; j < k && nums[k] == nums[k + 1]; k--); //过滤重复r
            }
        }
    }
    *returnSize = idx;
    return ans;
}

//方法二：排序加双指针(通过j下标去重)
int cmp(const void* p1, const void* p2)
{
    return *(int*)p1 - *(int*)p2;
}
int** threeSum(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    qsort(nums, numsSize, sizeof(int), cmp);
    int** ans = malloc(sizeof(int*) * numsSize * numsSize);
    *returnColumnSizes = malloc(sizeof(int) * numsSize * numsSize);
    int idx = 0;
    for (int i = 0; i < numsSize - 2; i++)
    {
        if (i > 0 && nums[i] == nums[i - 1]) continue;
        if (nums[i] + nums[i + 1] + nums[i + 2] > 0) break;
        if (nums[i] + nums[numsSize - 1] + nums[numsSize - 2] < 0)  continue;
        int j = i + 1, k = numsSize - 1;
        while (j < k)
        {
            int sum = nums[i] + nums[j] + nums[k];
            if (sum == 0)
            {
                if (j == i + 1 || nums[j] != nums[j - 1])
                {
                    int* tuple = malloc(sizeof(int) * 3);
                    tuple[0] = nums[i];
                    tuple[1] = nums[j];
                    tuple[2] = nums[k];
                    ans[idx] = tuple;
                    (*returnColumnSizes)[idx++] = 3;
                }
                j++;
                k--;
            }
            else if (sum < 0)
                j++;
            else
                k--;
        }
    }
    *returnSize = idx;
    return ans;
}
