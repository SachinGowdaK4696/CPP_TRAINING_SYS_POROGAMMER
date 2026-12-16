#include <iostream>
#include <string>
#include <unordered_map>

int main() {
  std::unordered_map<int, std::string> names;
  names.reserve(8);
  const auto buckets = names.bucket_count();
  names.emplace(1, "a");
  names.emplace(2, "b");
  names.emplace(3, "c");
  const bool stable_buckets = names.bucket_count() == buckets;
  std::cout << "buckets=" << names.bucket_count() << " b=" << names.at(2) << '\n';
  return (stable_buckets && names.at(2) == "b") ? 0 : 1;
}
