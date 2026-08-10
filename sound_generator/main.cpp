#include <miniaudio.h>

#include <cmath>
#include <cstdint>
#include <iostream>
#include <numbers>

namespace
{
constexpr double kFrequencyHz = 440.0;
constexpr float kAmplitude = 0.15F;

struct SineOscillator
{
    double phase = 0.0;
    double phaseIncrement = 0.0;

    void prepare(const std::uint32_t sampleRate) noexcept
    {
        phase = 0.0;
        phaseIncrement = 2.0 * std::numbers::pi * kFrequencyHz
                         / static_cast<double>(sampleRate);
    }

    [[nodiscard]] float nextSample() noexcept
    {
        const auto sample = kAmplitude * static_cast<float>(std::sin(phase));

        phase += phaseIncrement;
        if (phase >= 2.0 * std::numbers::pi)
            phase -= 2.0 * std::numbers::pi;

        return sample;
    }
};

void audioCallback(
    ma_device* device,
    void* output,
    const void* input,
    const ma_uint32 frameCount) noexcept
{
    static_cast<void>(input);

    auto* oscillator = static_cast<SineOscillator*>(device->pUserData);
    auto* frames = static_cast<float*>(output);
    const auto channelCount = device->playback.channels;

    for (ma_uint32 frame = 0; frame < frameCount; ++frame)
    {
        const float sample = oscillator->nextSample();
        const ma_uint64 frameOffset = static_cast<ma_uint64>(frame) * channelCount;

        for (ma_uint32 channel = 0; channel < channelCount; ++channel)
            frames[frameOffset + channel] = sample;
    }
}

} // namespace

int main()
{
    constexpr ma_uint32 sampleRate = 48'000;

    SineOscillator oscillator;
    oscillator.prepare(sampleRate);

    ma_device_config config = ma_device_config_init(ma_device_type_playback);
    config.playback.format = ma_format_f32;
    config.playback.channels = 2;
    config.sampleRate = sampleRate;
    config.dataCallback = audioCallback;
    config.pUserData = &oscillator;

    ma_device device{};
    if (ma_device_init(nullptr, &config, &device) != MA_SUCCESS)
    {
        std::cerr << "Failed to open the default audio output device.\n";
        return 1;
    }

    if (ma_device_start(&device) != MA_SUCCESS)
    {
        std::cerr << "Failed to start the audio output device.\n";
        ma_device_uninit(&device);
        return 1;
    }

    std::cout << "Playing a " << kFrequencyHz << " Hz sine wave through: "
              << device.playback.name << '\n'
              << "Press Enter or Ctrl+C to stop.\n";

    std::cin.get();

    ma_device_uninit(&device);
    return 0;
}
