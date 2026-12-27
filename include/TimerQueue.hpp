#pragma once
#include <map>
#include <sys/timerfd.h>
#include "ITimerQueue.hpp"



class TimerQueue: public ITimerQueue {
	std::multimap<ITimerQueue::timePoint, 
		std::pair<ITimerQueue::timerId, ITimerQueue::callback>> timePointToCb;

	std::unordered_map<ITimerQueue::timerId, ITimerQueue::timePoint> idToTime;

	int timerFd{-1};
	ITimerQueue::timerId thisTimerId{3};
	
	void updateSystemTimer(ITimerQueue::timePoint tp);
	void stopSystemTimer();

public:
	TimerQueue();

	ITimerQueue::timerId addTimer(ITimerQueue::timePoint tp, ITimerQueue::callback cb) override;
	void cancelTimer(ITimerQueue::timerId const& tid) override;

	~TimerQueue() override;
};
