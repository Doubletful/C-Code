//LeetCode    15.三数之和

//方法一：排序加双指针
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
        if (i > 0 && nums[i] == nums[i - 1]) continue; //过滤重复的情况(i相同时，这次集合是上一次集合的子集)
        if (nums[i] + nums[i + 1] + nums[i + 2] > 0) break; //剪枝
        if (nums[i] + nums[numsSize - 1] + nums[numsSize - 2] < 0) continue; //剪枝
        int l = i + 1, r = numsSize - 1;
        while (l < r)
        {
            int sum = nums[i] + nums[l] + nums[r];
            if (sum > 0)
                r--;
            else if (sum < 0)
                l++;
            else
            {
                int* touple = malloc(sizeof(int) * 3);
                touple[0] = nums[i];
                touple[1] = nums[l];
                touple[2] = nums[r];
                ans[idx] = touple;
                (*returnColumnSizes)[idx++] = 3;
                for (l++; l < r && nums[l] == nums[l - 1]; l++); //过滤重复l
                for (r--; l < r && nums[r] == nums[r + 1]; r--); //过滤重复r
            }
        }
    }
    *returnSize = idx;
    return ans;
}
