/*
대충 2시간 걸림 답지도 봤는디..ㅠㅠ

convex hull을 구하는 문제

1. ccw : a->b, a->c 벡터가 시계 반대 방향 / 시계 방향 / 일직선인지 판별

우선 기준점을 잡자.
해당 기준점을 반드시 convex hull에 포함되어야만 한다.
그런 점은 x,y가 가장 작은 값 또는 x,y가 가장 큰 값, ... 이렇게 있을 것이다.

그 기준점을 기준으로 반시계로 정렬을 때리자.
ccw > 0 이면 반시계이니 그걸 이용하면 된다.

이제 기준점에서 시작하면서 다음 점을 찾고 ccw > 0이면 추가 아니면 <= 0이면 전의 값 제거 후 다시 조건 판단을 계속해야함 다음 점 추가
이것을 반복한다.
<=0 일 때 '='이 들어간 이유는 일직선 상에 있을 때 더 먼 것을 선택해야 하기에 전의 값을 제거해야 한다.


그런데! 여기서 문!제!발!생
ccw = 0 인 경우를 생각해보자
기준점과 일직선 상에 존재하는 것이다.

만약 더 가까운 것을 먼저 선택한다고 생각해보자.
그럼 점점 먼 것을 선택하게 되고, 이때는 ccw < 0일 것이다.
그래서 그래서 가까운 점은 사라지고 먼 것을 선택하게 된다.

반대의 경우, 즉, 더 먼 것을 먼저 선택하면
그 다음의 점은 더 가까운 것이 되고, 이 때 ccw > 0이 된다.
즉, 문제 없다는 상황이 될 수 있다. 만약 이후에도 점을 계속 선택할 수 있다면 문제가 없을 수도 있다.
다만, 마지막에 저런 상황이 생기게 되면
4 3 
5   2
1
위와 같이 4 뒤에 1이 연결되어야 하지만 5가 연결되고 끝나는 그런 경우가 생길 수 있다는 것이다.

또, 처음에 저런 상황이 생기는 경우도 문제가 된다.
6 5
    4
1 3 2
2가 선택되고 그다음으로 3이 선택되는데 ccw=0이기에 2가 제거되고 3이 선택된다. 이렇게 되면 문제가 발생하게 됨

그래서 더 가까운 것을 먼저 선택하는 것이 타당하다.

*/

#include <bits/stdc++.h>
#define endl '\n'
#define forr(i, a, b) for (auto i = a; i != b; i++)
#define fore(i, a, b) for (int i = b - 1; i >= a; i--)
#define all(v) v.begin(), v.end()

using namespace std;
using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

int n;
vector<pll> points;
stack<pll> convex;

int ccw(pll a, pll b) {
  ll tmp = a.first * b.second - a.second * b.first;
  return tmp > 0 ? 1 : (tmp < 0 ? -1 : 0);
}
int ccw(pll a, pll b, pll c) {
  return ccw({b.first - a.first, b.second - a.second},
             {c.first - a.first, c.second - a.second});
}
ll dist(pll a, pll b) {
  return (a.first - b.first) * (a.first - b.first) +
         (a.second - b.second) * (a.second - b.second);
}

void solve() {
  auto min_iter = min_element(all(points));
  swap(*points.begin(), *min_iter);
  auto min_val = *points.begin();
  for (auto& i : points) {
    i = {i.first - min_val.first, i.second - min_val.second};
  }
  sort(points.begin() + 1, points.end(), [](pll a, pll b) {
    auto ccw_ = ccw(a, b);
    if (ccw_ == 0) return dist({0, 0}, a) < dist({0, 0}, b);
    return ccw_ > 0;
  });
  convex.push(points[0]);
  convex.push(points[1]);
  forr(i, 2, n) {
    auto c = points[i];
    while (convex.size() >= 2) {
      auto b = convex.top();
      convex.pop();
      auto a = convex.top();
      auto ccw_ = ccw(a, b, c);
      if (ccw_ > 0) {
        convex.push(b);
        break;
      }
    }
    convex.push(c);
  }
  cout << convex.size();
}

int main() {
  ios_base::sync_with_stdio(0), cin.tie(0);
  cin >> n;
  points.resize(n);
  for (auto& i : points) cin >> i.first >> i.second;
  solve();
  return 0;
}