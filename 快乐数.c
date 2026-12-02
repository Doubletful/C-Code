//LeetCode    202.快乐数

//一二三方法共用函数
int getSum(int n)
{
    int sum = 0;
    while (n)
    {
        sum += (n % 10) * (n % 10);
        n /= 10;
    }
    return sum;
}

//方法一：哈希判断
bool isHappy(int n) {
    //INT_MAX共十位，n过程中最多等于9 * 9 * 10 = 810
    bool hash[811] = {0};
    while (n != 1)
    {
        n = getSum(n);
        if (hash[n])
            return false;
        hash[n]++;
    }
    return true;
}

//方法二：数学(非正式解法)
bool isHappy(int n) {
    while (n != 1)
    {
        //1~INT_MAX中只有这一个循环，任何无限循环的数其过程中都会等于以下数字
        if (n == 4 || n == 16 || n == 37 || n == 58 || n == 89 || n == 145 || n == 42 || n == 20)
            return false;
        n = getSum(n);
    }
    return true;
}

//方法三：快慢指针
bool isHappy(int n) {
    int slow = n, fast = n;
    do
    {
        slow = getSum(slow);
        fast = getSum(fast);
        fast = getSum(fast);
    }
    while (slow != fast);
    return slow == 1;
}
