// Search Algorithm 
// Copyright 2026 Daynlight
// Licensed under the GNU General.
// See LICENSE file for details.



#pragma once
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#include "i_benchmark_struct.h"
#include "../rmap/rmap.h"



class BenchmarkRmapSearch : public IBenchmarkStruct<double> {
private:
  std::vector<double> data;
  long n = 0;
  double lo_val = 0.0;
  double hi_val = 0.0;
  bool raw = true;
  double off = 0.0;
  double scl = 1.0;
  std::chrono::duration<double, std::milli> prepare_time{};
  std::chrono::duration<double, std::milli> search_time{};
  long long checksum = 0;



public:
  BenchmarkRmapSearch() = default;
  ~BenchmarkRmapSearch() { release(); }



private:
  void release() {
    free(star_r);
    star_r = nullptr;
  }



  long findNearest(double r) const {
    if (r <= lo_val) return 0;
    if (r >= hi_val) return n - 1;

    const double rs = raw ? r : (r - off) * scl;

    long vLower, vHigher;
    rmap_closest(rs, &vLower, &vHigher, 0, n); 
    long k = binarysearch_orig(vLower - 1, vHigher, rs);

    if (!((k == 0 || star_r[k] < rs) && (k == n || star_r[k + 1] >= rs)))
      k = binarysearch_orig(0, n, rs);

    if (k < 1)  return 0;
    if (k >= n) return n - 1;
    const double a = raw ? star_r[k]     : data[k - 1];
    const double b = raw ? star_r[k + 1] : data[k];
    return (r - a <= b - r) ? k - 1 : k;
  }



public:
  void setData(std::vector<double> d) {
    data = std::move(d);
    std::sort(data.begin(), data.end());
    n = (long)data.size();
  };



  void freeData() {
    data.clear();
    data.shrink_to_fit();
    release();
    n = 0;
    checksum = 0;
  };



  void prepare() {
    auto start_build = std::chrono::high_resolution_clock::now();

    release();
    if (n > 0) {
      lo_val = data.front();
      hi_val = data.back();

      raw = (lo_val >= 0.0 && hi_val < 9.99);
      if (raw) {
        off = 0.0;
        scl = 1.0;
      } else {
        off = lo_val;
        const double span = hi_val - lo_val;
        scl = span > 0.0 ? 9.99 / span : 1.0;
      }

      star_r = (double *)calloc((size_t)n + 1, sizeof(double));
      if (raw) for (long i = 0; i < n; ++i) star_r[i + 1] = data[i];
      else     for (long i = 0; i < n; ++i) star_r[i + 1] = (data[i] - off) * scl;

      rMAP[0][0] = rMAP[0][1] = -1;
      rmapBuild((int)n);
    }

    auto end_build = std::chrono::high_resolution_clock::now();
    prepare_time = end_build - start_build;
  };



  void search(std::vector<double> test) {
    if (n == 0) return;
    auto start_std = std::chrono::high_resolution_clock::now();
    for (size_t i = 0; i < test.size(); ++i)
      checksum += data[findNearest(test[i])];
    auto end_std = std::chrono::high_resolution_clock::now();
    search_time = end_std - start_std;
  };



public:
  std::string getName() const {
    return "Rmap Search";
  };



  double getPrepareTime() const {
    return prepare_time.count();
  };



  double getSearchTime() const {
    return search_time.count();
  };



  long long getChecksum() const {
    return checksum;
  };



  void printInfo() const {
    long filled = 0;
    for (long i = 0; i <= 999999; ++i)
      if (rMAP[i][0] > 0) ++filled;
    std::cout << "Rmap: n=" << n
              << ", RMAP_DIGITS=" << RMAP_DIGITS
              << ", mode=" << (raw ? "raw (no scaling)" : "scaled to [0, 9.99]")
              << ", filled cells=" << filled << " / 1000000\n";
  };
};
