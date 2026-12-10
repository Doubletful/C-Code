//LeetCode    34.在排序数组中查找元素的第一个和最后一个位置

//方法一：二分查找
int lfind(int* nums, int size, int target)
{
    int l = 0, r = size - 1;
    while (l <= r)
    {
        int i = l + (r - l) / 2;
        if (nums[i] >= target)
            r = i - 1;
        else
            l = i + 1;
    }
    return l;
}
int* searchRange(int* nums, int numsSize, int target, int* returnSize) {
    int* ans = malloc(sizeof(int) * 2);
    *returnSize = 2;
    ans[0] = lfind(nums, numsSize, target);
    if (ans[0] == numsSize || nums[ans[0]] != target)
    {
        ans[0] = ans[1] = -1;
        return ans;
    }
    ans[1] = lfind(nums, numsSize, target + 1) - 1;
    return ans;
}
