/*
** EPITECH PROJECT, 2022
** B-CCP-400-MAR-4-1-theplazza-mathieu.bonnieu
** File description:
** kitchen.cpp
*/

#include "plazza.hpp"
#include "frigo.cpp"
#include "safequeue.hpp"
#include "thread.hpp"

class IPC {
    private:
        int socketClient;
        struct sockaddr_in addrClient;
        fd_set rfds;
        void selecto() {
            FD_ZERO(&rfds);
            FD_SET(socketClient, &rfds);
            FD_SET(0, &rfds);

            int flags = fcntl(socketClient, F_GETFL, 0);
            fcntl(socketClient, F_SETFL, flags | O_NONBLOCK);
            timeval timeout;
            timeout.tv_sec = 0;
            timeout.tv_usec = 0;
            int activity = select(socketClient + 1, &rfds, NULL, NULL, &timeout);
            if (activity < 0) {
                exit(EXIT_FAILURE);
            }
        }
    public:
        IPC() {}
        void ipc_init() {
            socketClient = socket(AF_INET, SOCK_STREAM, 0);
            addrClient.sin_addr.s_addr = inet_addr("127.0.0.1");
            addrClient.sin_family = AF_INET;
            addrClient.sin_port = htons(PORT);
            connect(socketClient, (const struct sockaddr *)&addrClient, sizeof(addrClient));
        }

        std::string receive() {
            this->selecto();
            int x = 0; char buffer[3200];
            if (FD_ISSET(socketClient, &rfds)) {
                if (x = read(socketClient, buffer, 3200) == 0) exit(0);
                if (x != -1) {
                    return buffer;
                }
            }
            return "";
        }
        void send(std::string mess) {
            dprintf(socketClient, mess.c_str());
        }
};

class sockets_kit {
    private:
        auto get_elapsed_time(std::chrono::steady_clock::time_point Time) {
            auto currentTime = std::chrono::steady_clock::now();
            auto elapsedTime = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - Time).count();
            return elapsedTime;
        }
        void add_ing(std::condition_variable *wait_ing) {
            std::cout << "kit:" << "new ingredients arrived" << std::endl;
            frig.add_all();
            wait_ing->notify_one();
        }
        void print_ing() {
            std::map<std::string, int> test = frig.get_list_ing();
            for (const auto& pair : test) {
                int key = pair.second;
                std::string value = pair.first;
                std::cout << "kit:" << "ing : " << key << ", nombre : " << value << std::endl;
            }
        }
        void check_timer() {
            if(this->get_elapsed_time(this->toppingsTime) >= this->time_cooldown){
                this->add_ing(&wait_ing);
                this->toppingsTime = std::chrono::steady_clock::now();
                std::string str = std::to_string(_queue.get_size());
                ipc.send("automatic message: " + str);
            };
            if(this->get_elapsed_time(this->startTime) > 5000 && std::all_of(list_waiting.begin(), list_waiting.end(), [](bool value) {return !value;}) == true)
            {
                // this->print_ing();
                std::cout << "kit:" << "kitchen closed" << std::endl;
                end_thread = true;
                ipc.send("000");
                for (int x = 0; x < this->cookers.size(); x++) {
                    cookers[x]->End();
                }
                exit(0);
            };
        }

    public:
        IPC ipc;
        int time_cooldown;
        std::chrono::steady_clock::time_point startTime;
        std::chrono::steady_clock::time_point toppingsTime;
        frigo frig;
        int n_cook;
        int multi;
        bool end_thread;
        queue::SafeQueue _queue;
        std::vector<thread::IThread *> cookers;
        std::vector<bool> list_waiting;

        std::mutex mtx;
        std::condition_variable wait_ing;

        sockets_kit(int mul, int n_cooks, int val_time, std::vector<std::vector<int>> pizz) {
            end_thread = false;
            multi = mul;
            n_cook = n_cooks;
            time_cooldown = val_time;
            for(int x = 0; x < n_cooks; x++)
                list_waiting.push_back(false);
            for(int x = 0; x < pizz.size(); x++) {
                while(pizz[x][2] > 0) {
                    if(pizz[x][0] == 1) _queue.push(new pizza::Regina(pizz[x][1]));
                    else if(pizz[x][0] == 2) _queue.push(new pizza::Margarita(pizz[x][1]));
                    else if(pizz[x][0] == 4) _queue.push(new pizza::Americana(pizz[x][1]));
                    else if(pizz[x][0] == 8) _queue.push(new pizza::Fantasia(pizz[x][1]));
                    pizz[x][2] -= 1;
                }
            }
        }
        ~sockets_kit() {
            for (int j = 0; j < this->n_cook; j++) {
                cookers[j]->End();
            }
        }

        void do_cookers(int index)
        {
            while (end_thread == false) {
                usleep(10000);
                pizza::IPizza *tempo = _queue.Pop();
                // std::cout << "t" << std::endl;
                if (this->frig.is_cookable(tempo) == true) {
                    this->frig.do_pizza(tempo, this->multi, &(this->startTime));
                } else {
                    std::unique_lock<std::mutex> lock(mtx);
                    this->startTime = std::chrono::steady_clock::now();
                    list_waiting[index] = true;
                    std::cout << "cooker " << index << " j'attend les ingredients" << std::endl;
                    this->wait_ing.wait(lock);
                    std::cout << "cooker " << index << " c'est bon je fais la pizza" << std::endl;
                    list_waiting[index] = false;
                    startTime = std::chrono::steady_clock::now();
                    this->frig.do_pizza(tempo, this->multi, &(this->startTime));
                }
            }
        }

        void start_kit() {
            ipc.ipc_init();
            startTime = std::chrono::steady_clock::now();
            toppingsTime = std::chrono::steady_clock::now();
            std::cout << "kit:" << "nouvelle kitchen" << std::endl;
            for (int j = 0; j < this->n_cook; ++j) {
                cookers.push_back(new thread::Thread());
                cookers.back()->Start([this](int index) { do_cookers(index); }, j);
            }
            while(1) {
                std::string mess = ipc.receive();
                if(mess != "") {
                    if(std::strncmp(mess.c_str(), "100", 3) == 0) {
                        if(_queue.get_size() < this->n_cook * 2) {
                            ipc.send("101");
                        } else {
                            ipc.send("102");
                        }
                    }
                    if(std::strncmp(mess.c_str(), "300", 3) == 0) {
                        std::cout << "--status---------------" << std::endl;
                        this->print_ing();
                        std::cout << "-----------------------" << std::endl;
                    }
                    if(std::strncmp(mess.c_str(), "200", 3) == 0) {
                        std::stringstream ss(mess);
                        std::vector<int> vals;
                        int val;
                        while (ss >> val)
                            vals.push_back(val);
                        if(vals[1] == 1) _queue.push(new pizza::Regina(vals[2]));
                        else if(vals[1] == 2) _queue.push(new pizza::Margarita(vals[2]));
                        else if(vals[1] == 4) _queue.push(new pizza::Americana(vals[2]));
                        else if(vals[1] == 8) _queue.push(new pizza::Fantasia(vals[2]));
                    }
                }
                this->check_timer();
            }
        }

};


//margarita XL x3
//regina XL x3
//Americana XL x3
//fantasia XL x13