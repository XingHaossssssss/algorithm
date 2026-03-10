import bisect

class Soultion:
    def minSubArrayLen1(self, s: int, nums: list) -> list: 
        if not nums: return 0

        n = len(nums)
        ans = n+1
        for i in range(n):
            sums = 0
            for j in range(i, n):
                sums += nums[j]
                if sums >= s:
                    ans = min(ans, j-i+1)
                    break
        return 0 if ans == n+1 else ans

    def minSubArrayLen2(self, s:int, nums: list) -> list:
        if not nums: return 0

        n = len(nums)
        ans = n+1
        sums = [0]
        for i in range(n):
            sums.append(sums[-1] + nums[i])
        
        for i in range(1, n+1):
            target = s + sums[i-1]
            bound = bisect.bisect_left(sums, target)
            if bound != len(sums):
                ans = min(ans, bound - (i-1))

        return 0 if ans == n+1 else ans

    def minSubArrayLen(self, s:int, nums:list) -> list:
        n = len(nums)
        left, right = 0, 0
        ans = n + 1
        sums = 0
        while right < n:
            sums += nums[right]
            while sums >= s:
                sums -= nums[left]
                ans = min(ans, right - left + 1)
                left += 1
            right += 1
        return 0 if ans == n+1 else ans


if __name__ == "__main__":
    nums = [2, 3, 1, 2, 4, 3]
    target = 7
    s = Soultion()
    print(s.minSubArrayLen(target, nums))