#include "mengine/engine.hpp"

#include <SDL3/SDL.h>

#include <atomic>
#include <charconv>
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <string_view>
#include <stop_token>
#include <thread>

int main(int argc, char** argv) {
    mengine::EngineHost engine;
    mengine::EngineConfig config;
    config.application_name = "MEngine Vulkan 1.1 Triangle";
    config.width = 1280;
    config.height = 720;
    config.create_window = true;
    config.enable_vulkan = true;
    config.validation = true;
    config.vertex_shader_path = MENGINE_TRIANGLE_VERTEX_SPV;
    config.fragment_shader_path = MENGINE_TRIANGLE_FRAGMENT_SPV;
    config.capability_report_path = "mengine-vulkan-capabilities.json";
    int auto_close_ms = 0; // Test-only bounded run; normal app use remains interactive.

    for (int i = 1; i < argc; ++i) {
        const std::string_view argument(argv[i]);
        if (argument == "--gpu" && i + 1 < argc) {
            const std::string_view preference(argv[++i]);
            if (preference == "integrated") config.gpu_preference = mengine::graphics::GpuPreference::PreferIntegrated;
            else if (preference == "discrete") config.gpu_preference = mengine::graphics::GpuPreference::PreferDiscrete;
            else if (preference == "auto") config.gpu_preference = mengine::graphics::GpuPreference::Automatic;
            else {
                std::cerr << "Unknown GPU preference: " << preference << " (expected auto, integrated or discrete)\n";
                return 64;
            }
        } else if (argument == "--gpu-uuid" && i + 1 < argc) {
            config.preferred_device_uuid = argv[++i];
        } else if (argument == "--no-validation") {
            config.validation = false;
        } else if (argument == "--auto-close-ms" && i + 1 < argc) {
            const std::string_view value(argv[++i]);
            const auto parsed = std::from_chars(value.data(), value.data() + value.size(), auto_close_ms);
            if (parsed.ec != std::errc{} || parsed.ptr != value.data() + value.size() ||
                auto_close_ms < 100 || auto_close_ms > 600000) {
                std::cerr << "Invalid --auto-close-ms value (expected 100..600000 milliseconds)\n";
                return 64;
            }
        } else {
            std::cerr << "Usage: mengine_triangle [--gpu auto|integrated|discrete] [--gpu-uuid HEX] "
                         "[--no-validation] [--auto-close-ms 100..600000]\n";
            return 64;
        }
    }

    auto initialized = engine.initialize(config);
    if (!initialized) {
        std::cerr << "MEngine initialization failed: " << initialized.error().message
                  << " [" << initialized.error().source << "]\n";
        return 1;
    }

    if (auto_close_ms > 0) {
        std::cout << "MEngine Vulkan 1.1 triangle is running. Automatic close in "
                  << auto_close_ms << " ms.\n" << std::flush;
    } else {
        std::cout << "MEngine Vulkan 1.1 triangle is running. Close the window to exit.\n" << std::flush;
    }

    // The Arch regression workflow needs a deterministic, non-interactive exit.
    // Keep the default application behavior interactive; only an explicit
    // --auto-close-ms request queues SDL_EVENT_QUIT after a bounded interval.
    std::mutex auto_close_mutex;
    std::condition_variable_any auto_close_cv;
    std::jthread auto_close_thread;
    std::atomic_bool auto_close_failed{false};
    if (auto_close_ms > 0) {
        std::cerr << "[mengine-triangle-test] Automatic close scheduled after "
                  << auto_close_ms << " ms\n";
        auto_close_thread = std::jthread([&](std::stop_token stop_token) {
            std::unique_lock lock(auto_close_mutex);
            auto_close_cv.wait_for(lock, stop_token, std::chrono::milliseconds(auto_close_ms), [] { return false; });
            if (stop_token.stop_requested()) return;
            lock.unlock();

            SDL_Event quit_event{};
            quit_event.type = SDL_EVENT_QUIT;
            if (!SDL_PushEvent(&quit_event)) {
                auto_close_failed.store(true, std::memory_order_release);
                std::cerr << "[mengine-triangle-test] Failed to queue SDL_EVENT_QUIT: " << SDL_GetError() << '\n';
            } else {
                std::cerr << "[mengine-triangle-test] SDL_EVENT_QUIT queued\n";
            }
        });
    }

    auto run_result = engine.run();
    if (auto_close_thread.joinable()) {
        auto_close_thread.request_stop();
        auto_close_cv.notify_all();
        auto_close_thread.join();
    }
    if (!run_result) {
        std::cerr << "MEngine render loop failed: " << run_result.error().message
                  << " [" << run_result.error().source << "]\n";
        engine.shutdown();
        return 2;
    }
    engine.shutdown();
    if (auto_close_failed.load(std::memory_order_acquire)) return 3;
    return 0;
}
