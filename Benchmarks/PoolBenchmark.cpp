#include "Memory/ObjectPool.hpp"
#include <chrono>
#include <iostream>
#include <memory>
#include <vector>
int main() {
    using Clock=std::chrono::steady_clock;
    constexpr int rounds=10000, batch=256;
    long long sum=0;
    auto start=Clock::now();
    for(int r=0;r<rounds;++r) {
        std::vector<std::unique_ptr<int>> objects; objects.reserve(batch);
        for(int i=0;i<batch;++i) objects.push_back(std::make_unique<int>(i+r));
        for(const auto& p:objects) sum+=*p;
    }
    auto heap=Clock::now()-start;
    rpg::ObjectPool<int,batch> pool;
    using Handle=rpg::ObjectPool<int,batch>::Handle;
    std::array<Handle,batch> handles{};
    start=Clock::now();
    for(int r=0;r<rounds;++r) {
        for(int i=0;i<batch;++i) handles[i]=pool.acquire(i+r).value();
        for(auto h:handles) { sum+=*pool.get(h); pool.release(h); }
    }
    auto pooled=Clock::now()-start;
    std::cout<<"Heap (us): "<<std::chrono::duration_cast<std::chrono::microseconds>(heap).count()
             <<"\nPool (us): "<<std::chrono::duration_cast<std::chrono::microseconds>(pooled).count()
             <<"\nChecksum: "<<sum<<'\n';
}
