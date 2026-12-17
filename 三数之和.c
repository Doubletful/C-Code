//LeetCode    15.三数之和

//方法一：排序加双指针
int cmp(const void* p1, const void* p2)
{
    return *(int*)p1 - *(int*)p2;
}
int** threeSum(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    qsort(nums, numsSize, sizeof(int), cmp);
    
}
