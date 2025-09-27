/*
** EPITECH PROJECT, 2022
** IPC PLAZZA MARCHE PAS
** File description:
** safequeue.hpp
*/

#include "plazza.hpp"
#include "pizza.hpp"

namespace queue
{
    class ISafeQueue {
        public :
            virtual ~ ISafeQueue () = default ;
            virtual void push (pizza::IPizza *value) = 0;
            virtual pizza::IPizza *Pop () = 0;
            virtual int get_size () = 0;
    };

    class SafeQueue {
        public :
            ~SafeQueue () {};
            void push (pizza::IPizza * value) {
                mtx.lock();
                _queue.push(value);
                mtx.unlock();
                queueEmpty.notify_one();
            };
            pizza::IPizza *Pop () {
                pizza::IPizza *piz;
                if (this->get_size() <= 0) {
                    std::unique_lock<std::mutex> lock(mtx);
                    queueEmpty.wait(lock);
                }
                piz = _queue.front();
                _queue.pop();
                return piz;
            };
            int get_size() {
                mtx.lock();
                int val = _queue.size();
                mtx.unlock();
                return val;
            }
        private:
            std::mutex mtx;
            std::condition_variable queueEmpty;
            std::queue<pizza::IPizza *> _queue;
    };
}