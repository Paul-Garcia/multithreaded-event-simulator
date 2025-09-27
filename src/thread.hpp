/*
** EPITECH PROJECT, 2022
** IPC PLAZZA MARCHE PAS
** File description:
** thread.hpp
*/

#include "plazza.hpp"

namespace thread {
    class IThread {
        public:
            virtual ~IThread() = default;
            virtual int Get_status() = 0;
            virtual void Start(std::function<void(int index)> threadF, int index) = 0;
            virtual void End() = 0;
    };

    class Thread : public IThread {
    public:
        Thread() {
            _status = stat::Idle;
        };
        ~Thread(){};
        int Get_status() {
            return _status;
        }
        void Start(std::function<void(int index)> threadF, int index) {
            _thread = std::thread(threadF, index);
            _status = stat::Running;
        }
        void End() {
            _thread.join();
            _status = stat::Dead;
        }
    private:
        enum stat { Idle, Running, Dead };
        int _status;
        std::thread _thread;
    };
}