/*
25:55

중앙값을 구하는 문제.
값을 받았을 때 중앙값이 달라지는 경우 왼쪽 혹은 오른쪽으로 이동해야함
그걸 pq를 이용해서 해결한다. 
왼쪽의 경우 왼쪽 중 가장 큰 것이 그 다음의 것이 될 것이고
오른쪽도 마찬가지로 가장 작은 것이 다음의 것이 될 것이다.
그래서 pq를 이용해서 왼쪽, 오른쪽을 관리하면 해결된다.

근데 이거 떠올리기 힘든 거 같음..ㅇㅅㅇ
*/

#include <bits/stdc++.h>
#define endl '\n'
#define range(i, a, b) for (int i = a; i < b; i++)

using namespace std;
using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

int n;

vector<int> ans;
void print_ans() {
  cout << (n + 1) / 2 << endl;
  int i = 0;
  for (auto a : ans) {
    cout << a << ' ';
    if (++i % 10 == 0) cout << endl;
  }
  if ((n + 1) / 2 % 10 != 0) cout << endl;
}

void solve() {
  ans.clear();
  cin >> n;
  int cnt = (n + 1) / 2;
  int mid;
  priority_queue<int, vector<int>, greater<int>> minpq;
  priority_queue<int> maxpq;
  cin >> mid;
  ans.push_back(mid);
  range(i, 1, n) {
    int a;
    cin >> a;
    if (a > mid)
      minpq.push(a);
    else
      maxpq.push(a);
    if (i % 2 == 0) {
      if (maxpq.size() == minpq.size())
        mid = mid;
      else if (maxpq.size() > minpq.size()) {
        minpq.push(mid);
        mid = maxpq.top();
        maxpq.pop();
      } else {
        maxpq.push(mid);
        mid = minpq.top();
        minpq.pop();
      }
      ans.push_back(mid);
    }
  }
  print_ans();
}

int main() {
  ios_base::sync_with_stdio(0), cin.tie(0);
  int t;
  cin >> t;
  while (t--) solve();
  return 0;
}