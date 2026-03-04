

class Solution:
    def sortedSquares1(self, nums: list[int])->list[int]:
        return sorted(num * num for num in nums)

    def sortedSquares(self, nums: list[int])->list[int]:
        n = len(nums)
        returnNums = [0]*n
        left = 0
        right = n - 1
        pos = right
        while left <= right:
            if nums[left]*nums[left] > nums[right] * nums[right]:
                returnNums[pos] = nums[left]*nums[left]
                left += 1
            else:
                returnNums[pos] = nums[right]*nums[right]
                right -= 1
            pos -= 1
        return returnNums

if __name__ == "__main__":
    nums = [-4,-1,0,3,10]
    s = Solution()
    ret = s.sortedSquares(nums)
    print("[", end="")
    for i in range(len(ret)):
        print(ret[i], end="")
        if i != len(ret) - 1:
            print(", ", end="")
    print("]")