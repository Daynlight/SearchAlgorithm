// Search Algorithm 
// Copyright 2026 Daynlight
// Licensed under the GNU General.
// See LICENSE file for details.



#pragma once
#include <random>
#include <vector>
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <string>
#include <cstdlib>

#include <fmt/base.h>
#include <fmt/color.h>

#include "i_benchmark_env.h"



class RDatBenchmarkEnv : public IBenchmarkEnv {
private:
  std::string file_path = (std::filesystem::path(__FILE__).parent_path() / "../../r.dat").string();
  bool have_bounds = false;
  double min_val = 0.0;
  double max_val = 1.0;



public:
  RDatBenchmarkEnv() = default;
  explicit RDatBenchmarkEnv(std::string path) : file_path(std::move(path)) {}
  ~RDatBenchmarkEnv() = default;



public:
  std::string getName() {
    return "r.dat Distribution";
  };



private:
  std::string resolvePath() const {
    if (!file_path.empty()) return file_path;
    std::string in_data = std::string(DATA_FOLDER) + "r.dat";
    if (std::filesystem::exists(in_data)) return in_data;
    return "r.dat";
  }



  bool load(std::vector<double> &out) {
    const std::string path = resolvePath();
    std::ifstream file(path);
    if (!file) {
      fmt::println(fg(fmt::color::red), "Error: Could not open {} for reading.", path);
      return false;
    }

    std::string line;
    while (std::getline(file, line)) {
      if (!line.empty() && line.back() == '\r') line.pop_back();
      if (line.empty()) continue;
      char *end = nullptr;
      double v = std::strtod(line.c_str(), &end);
      if (end == line.c_str()) continue;
      out.push_back(v);
    }

    if (out.empty()) {
      fmt::println(fg(fmt::color::red), "Error: {} contains no numbers.", path);
      return false;
    }

    auto mm = std::minmax_element(out.begin(), out.end());
    min_val = *mm.first;
    max_val = *mm.second;
    have_bounds = true;
    return true;
  }



public:
  std::vector<double> prepare_data() {
    fmt::println(fg(fmt::color::pink), "=== Loading Data from {} ===", resolvePath());

    std::vector<double> data;
    if (load(data))
      fmt::println(fg(fmt::color::green), "Successfully loaded size: {}", data.size());

    fmt::println(fg(fmt::color::pink), "\nsize: {}", data.size());
    return data;
  };



  std::vector<double> prepare_testing_data() {
    const double rStart = 0.00001;
    const double rStep  = 0.00001;
    const int rTries    = static_cast<int>(4.0 / rStep);
    const int nrTries   = 1000;

    fmt::println(fg(fmt::color::pink), "Generating Queries for r.dat Case ({} x {})", rTries, nrTries);

    std::vector<double> test_targets;
    test_targets.reserve(static_cast<size_t>(rTries) * static_cast<size_t>(nrTries));

    double r = rStart;
    for (int ri = 0; ri < rTries; ri++) {
      r += rStep;
      for (int t = 0; t < nrTries; t++) test_targets.push_back(r);
    }

    return test_targets;
  };
};

