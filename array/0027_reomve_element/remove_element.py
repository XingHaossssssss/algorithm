

class Solution:
    def removeElement(self, nums: list[int], val: int) -> int:
        left = 0
        for right in range(len(nums)):
            if nums[right] != val:
                nums[left] = nums[right]
                left += 1
        return left
    
    def removeElementOptimize(self, nums: list[int], val: int) -> int:
        right = len(nums)
        left = 0
        while left < right:
            if nums[left] == val:
                nums[left] = nums[right-1]
                right -= 1
            else:
                left += 1
        return left


if __name__ == "__main__":
    nums = [3, 2, 2, 3]
    val = 3
    # nums = [0, 1, 2, 2, 3, 0, 4, 2]
    # val = 2
    s = Solution()
    ret = s.removeElementOptimize(nums, val)
    print(ret)
    print("[", end="") # end="" 标识不换行，且不添加默认的空格
    for i in range(ret):
        print(nums[i], end="")
        if i != ret - 1:
            print(", ", end="")
    print("]")