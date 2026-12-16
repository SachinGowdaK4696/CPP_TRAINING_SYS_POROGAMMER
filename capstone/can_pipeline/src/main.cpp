#include "pipeline/decoder.hpp"
#include "pipeline/pipeline.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <iostream>

namespace {

struct SyncMeasure {
  bool ok = false;
  std::uint64_t median_ns = 0;
  std::uint64_t frames_per_sec = 0;
};

SyncMeasure measure_sync() {
  constexpr std::size_t kSamples = 1000;
  std::array<std::uint64_t, kSamples> samples{};
  const pipeline::CanFrame frame = pipeline::make_speed_frame(1000, 1);
  const auto batch_start = std::chrono::steady_clock::now();
  for (std::size_t i = 0; i < kSamples; ++i) {
    const auto start = std::chrono::steady_clock::now();
    const pipeline::Decoded decoded = pipeline::decode_wheel_speed(frame);
    const auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::steady_clock::now() - start);
    if (!decoded.ok || decoded.raw != 1000 || elapsed.count() < 0) {
      return {};
    }
    samples[i] = static_cast<std::uint64_t>(elapsed.count());
  }
  const auto batch = std::chrono::duration_cast<std::chrono::nanoseconds>(
      std::chrono::steady_clock::now() - batch_start);
  if (batch.count() <= 0) {
    return {};
  }
  std::sort(samples.begin(), samples.end());
  SyncMeasure measure;
  measure.ok = true;
  measure.median_ns = samples[kSamples / 2];
  measure.frames_per_sec = (static_cast<std::uint64_t>(kSamples) * 1000000000ull) /
                           static_cast<std::uint64_t>(batch.count());
  return measure;
}

}  // namespace

int main() {
  const SyncMeasure sync = measure_sync();
  if (!sync.ok) {
    return 1;
  }

  pipeline::Pipeline pipe;
  const auto pipe_start = std::chrono::steady_clock::now();
  pipe.start();
  constexpr int kFrames = 200;
  int accepted = 0;
  for (int i = 0; i < kFrames; ++i) {
    const auto raw = static_cast<std::uint16_t>(i);
    const auto counter = static_cast<std::uint8_t>(i & 0xFF);
    if (pipe.submit(pipeline::make_speed_frame(raw, counter))) {
      ++accepted;
    }
  }
  pipe.stop();
  const auto pipe_elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(
      std::chrono::steady_clock::now() - pipe_start);
  if (pipe_elapsed.count() <= 0) {
    return 1;
  }
  const auto pipe_rate = (static_cast<std::uint64_t>(kFrames) * 1000000000ull) /
                         static_cast<std::uint64_t>(pipe_elapsed.count());

  const bool accounted = pipe.decoded() + pipe.rejected() +
                             static_cast<std::uint64_t>(pipe.dropped()) ==
                         static_cast<std::uint64_t>(kFrames);
  std::cout << "sync_median_ns=" << sync.median_ns
            << " sync_frames_per_s=" << sync.frames_per_sec
            << " pipeline_frames_per_s=" << pipe_rate << " decoded=" << pipe.decoded()
            << " dropped=" << pipe.dropped() << " accepted=" << accepted << '\n';
  return (accounted && pipe.rejected() == 0 &&
          pipe.decoded() == static_cast<std::uint64_t>(accepted))
             ? 0
             : 1;
}
