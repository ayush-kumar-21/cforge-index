#include <range/v3/all.hpp>
#include <vector>
int main() {
  std::vector<int> v{1, 2, 3, 4, 5, 6};
  int sum = 0;
  for (int x : v | ranges::views::filter([](int i) { return i % 2 == 0; }) | ranges::views::transform([](int i) { return i * i; })) sum += x;
  return sum != 56;
}
