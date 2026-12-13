# [Platinum V] Balanced Photo - 14449 

[문제 링크](https://acmicpc.net/problem/14449) 

### 성능 요약

메모리: 4968 KB, 시간: 37 ms, 언어: C++20

### 분류

자료 구조, 세그먼트 트리

### 제출 일자

2026년 12월 13일 18:59:00

### 문제 설명

<p>Farmer John is arranging his&nbsp;N&nbsp;cows in a line to take a photo (1 ≤ N ≤ 100,000). The height of the&nbsp;ith cow in sequence is&nbsp;h<sub>i</sub>, and the heights of all cows are distinct.</p>

<p>As with all photographs of his cows, FJ wants this one to come out looking as nice as possible. He decides that cow&nbsp;i&nbsp;looks "unbalanced" if&nbsp;L<sub>i </sub>and&nbsp;R<sub>i </sub>differ by more than factor of 2, where&nbsp;L<sub>i </sub>and&nbsp;R<sub>i</sub> are the number of cows taller than&nbsp;i&nbsp;on her left and right, respectively. That is,&nbsp;i&nbsp;is unbalanced if the larger of&nbsp;L<sub>i</sub> and&nbsp;R<sub>i</sub> is strictly more than twice the smaller of these two numbers. FJ is hoping that not too many of his cows are unbalanced.</p>

<p>Please help FJ compute the total number of unbalanced cows.</p>

### 입력 

 <p>The first line of input contains&nbsp;N. The next&nbsp;N&nbsp;lines contain&nbsp;h<sub>1</sub>…h<sub>N</sub>, each a nonnegative integer at most 1,000,000,000.</p>

### 출력 

 <p>Please output a count of the number of cows that are unbalanced.</p>

<p>&nbsp;</p>

