#include "performanceMoniter.h"

#include <algorithm>
#include <numeric>
#include <vector>
#include <cmath>

PerformanceMonitor::PerformanceMonitor()
{
}

void PerformanceMonitor::beginFrame()
{
    frameStart = Clock::now();

    physicsTime = 0.0;
    collisionTime = 0.0;
    constraintTime = 0.0;
    renderingTime = 0.0;
}

void PerformanceMonitor::endFrame()
{
    auto end = Clock::now();

    frameTime =
        std::chrono::duration<double, std::milli>(
            end - frameStart)
            .count();

    if (frameTime <= 0.0)
        return;

    currentFPS = 1000.0 / frameTime;

    totalFrames++;
    totalElapsed += frameTime;

    peakFrameTime = std::max(peakFrameTime, frameTime);

    fpsHistory.push_back(currentFPS);

    if (fpsHistory.size() > HISTORY_SIZE)
        fpsHistory.pop_front();

    logCSV();
}

void PerformanceMonitor::beginSection()
{
    sectionStart = Clock::now();
}

double PerformanceMonitor::endSection()
{
    auto end = Clock::now();

    return std::chrono::duration<double, std::milli>(
               end - sectionStart)
        .count();
}

// Setters

void PerformanceMonitor::setParticleCount(int count)
{
    particleCount = count;
}

void PerformanceMonitor::setCollisionChecks(
    unsigned long long count)
{
    collisionChecks = count;
}

void PerformanceMonitor::setPhysicsTime(double time)
{
    physicsTime = time;
}

void PerformanceMonitor::setCollisionTime(double time)
{
    collisionTime = time;
}

void PerformanceMonitor::setConstraintTime(double time)
{
    constraintTime = time;
}

void PerformanceMonitor::setRenderingTime(double time)
{
    renderingTime = time;
}

// Getters

double PerformanceMonitor::getFPS() const
{
    return currentFPS;
}

double PerformanceMonitor::getAverageFPS() const
{
    if (totalElapsed == 0.0)
        return 0.0;

    return totalFrames * 1000.0 / totalElapsed;
}

double PerformanceMonitor::getOnePercentLowFPS() const
{
    if (fpsHistory.empty())
        return 0.0;

    std::vector<double> sorted(
        fpsHistory.begin(), fpsHistory.end());

    std::sort(sorted.begin(), sorted.end());

    size_t count = std::max(
        size_t(1),
        static_cast<size_t>(
            std::ceil(sorted.size() * 0.01)));

    double sum = 0.0;

    for (size_t i = 0; i < count; i++)
        sum += sorted[i];

    return sum / count;
}

double PerformanceMonitor::getFrameTime() const
{
    return frameTime;
}

double PerformanceMonitor::getPeakFrameTime() const
{
    return peakFrameTime;
}

double PerformanceMonitor::getPhysicsTime() const
{
    return physicsTime;
}

double PerformanceMonitor::getCollisionTime() const
{
    return collisionTime;
}

double PerformanceMonitor::getConstraintTime() const
{
    return constraintTime;
}

double PerformanceMonitor::getRenderingTime() const
{
    return renderingTime;
}

int PerformanceMonitor::getParticleCount() const
{
    return particleCount;
}

unsigned long long PerformanceMonitor::getCollisionChecks() const
{
    return collisionChecks;
}

// CSV logging

void PerformanceMonitor::startCSV(
    const std::string &filename)
{
    csv.open(filename);

    if (csv.is_open())
    {
        csv << "Frame,Particles,FPS,AverageFPS,"
               "FrameTime,PeakFrameTime,"
               "PhysicsTime,CollisionTime,"
               "ConstraintTime,RenderingTime,"
               "CollisionChecks\n";
    }
}

void PerformanceMonitor::logCSV()
{
    if (!csv.is_open())
        return;

    csv << totalFrames << ","
        << particleCount << ","
        << currentFPS << ","
        << getAverageFPS() << ","
        << frameTime << ","
        << peakFrameTime << ","
        << physicsTime << ","
        << collisionTime << ","
        << constraintTime << ","
        << renderingTime << ","
        << collisionChecks << "\n";
}
