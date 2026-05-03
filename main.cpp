#include<iostream>
#include<mutex>
#include<thread>
#include <condition_variable>
#include <deque>


std::mutex mt;
std::condition_variable cond;
std::deque<int> buffer;
const unsigned int maxBufferSize = 10;

void producer(int val){
    while(val){
        std::unique_lock<std::mutex> locker(mt);
        cond.wait(locker,[](){return buffer.size()<maxBufferSize;});
        buffer.push_back(val);
        val--;
        locker.unlock();
        cond.notify_one();
    }
}

void consumer(){
    while(true){
        std::unique_lock<std::mutex> locker(mt);
        cond.wait(locker, [](){return buffer.size()>0;});
        int val = buffer.back();
        buffer.pop_back();
        std::cout<<"=========consumer=========: "<<val<<std::endl;
        locker.unlock();
        cond.notify_one();

    }
}

int main(){
    std::thread t1(producer,10);
    std::thread t2(consumer);

    t1.join();
    t2.join();

    return 0;
}
