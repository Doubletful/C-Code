//LeetCode    1.两数之和

//方法一：暴力查找
int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    for (int i = 0; i < numsSize; i++)
    {
        for (int j = i + 1; j < numsSize; j++)
        {
            if (nums[i] + nums[j] == target)
            {
                int* ans = malloc(sizeof(int) * 2);
                *returnSize = 2;
                ans[0] = i;
                ans[1] = j;
                break;
            }
        }
    }
    return ans;
}

//手动构建哈希后查找
