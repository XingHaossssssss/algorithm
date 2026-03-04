from typing import List

class Solution:
    def search(self, nums: List[int], target: int) -> int:
        for i in range(len(nums)):
            if nums[i] == target:
                return i
        return -1

    def searchB(self, nums: List[int], target: int) -> int:
        left = 0
        right = len(nums) - 1
        while left <= right:
            mid = left + (right - left) // 2
            if nums[mid] < target: left = mid + 1
            elif nums[mid] > target: right = mid - 1
            else: return mid
        return -1

if __name__ ==  "__main__" :
    nums = [-1, 0, 1, 2, 3]
    target = 0
    s = Solution()
    print(s.search(nums, target))
    print(s.searchB(nums, target))
