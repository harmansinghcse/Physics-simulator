
#pragma once

#include <chrono>
#include <deque>
#include <string>
#include <fstream>

class PerformanceMonitor
{
private:
    using Clock = std::chrono::steady_clock;

    Clock::time_point frameStart;
    Clock::time_point sectionStart;

    double frameTime = 0.0;
    double currentFPS = 0.0;

    double physicsTime = 0.0;
    double collisionTime = 0.0;
    double constraintTime = 0.0;
    double renderingTime = 0.0;

    double peakFrameTime = 0.0;

    double totalElapsed = 0.0;
    unsigned long long totalFrames = 0;

    int particleCount = 0;
    unsigned long long collisionChecks = 0;

    std::deque<double> fpsHistory;
    static constexpr size_t HISTORY_SIZE = 120;

    std::ofstream csv;

public:
    PerformanceMonitor();

    void beginFrame();
    void endFrame();

    void beginSection();
    double endSection();

    void setParticleCount(int count);
    void setCollisionChecks(unsigned long long count);

    void setPhysicsTime(double time);
    void setCollisionTime(double time);
    void setConstraintTime(double time);
    void setRenderingTime(double time);

    double getFPS() const;
    double getAverageFPS() const;
    double getOnePercentLowFPS() const;
    double getFrameTime() const;
    double getPeakFrameTime() const;

    double getPhysicsTime() const;
    double getCollisionTime() const;
    double getConstraintTime() const;
    double getRenderingTime() const;

    int getParticleCount() const;
    unsigned long long getCollisionChecks() const;

    void startCSV(const std::string &filename);
    void logCSV();
};
