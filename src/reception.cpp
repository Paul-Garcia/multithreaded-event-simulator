/*
** EPITECH PROJECT, 2022
** B-CCP-400-MAR-4-1-theplazza-mathieu.bonnieu
** File description:
** receptoin.cpp
*/

#include "plazza.hpp"
#include "parser.hpp"
#include "kitchen.cpp"

class IPC_FIXE
{
private:
    int socketfd;
    std::vector<int> kitche_soc;
    struct sockaddr_in serverAddr;
    socklen_t addrSize;
    fd_set readfds;
    int max_sd;

    void set_max_socket_set()
    {
        for (int x = 0; x < kitche_soc.size(); x++)
        {
            FD_SET(kitche_soc[x], &readfds);
            max_sd = (kitche_soc[x] >= max_sd) ? kitche_soc[x] : max_sd;
            // int flags = fcntl(kitche_soc[x], F_GETFL, 0);
            // fcntl(kitche_soc[x], F_SETFL, flags | O_NONBLOCK);
        }
    }

    void zero_set()
    {
        max_sd = socketfd;
        FD_ZERO(&readfds);
        FD_SET(socketfd, &readfds);
        FD_SET(0, &readfds);
    }
    void do_select()
    {
        // timeval timeout;
        // timeout.tv_sec = 0;
        // timeout.tv_usec = 0;
        int activity = select(max_sd + 1, &readfds, nullptr, nullptr, NULL);
        if (activity < 0)
            exit(EXIT_FAILURE);
        int new_socket, addrlen = sizeof(serverAddr);
        if (FD_ISSET(socketfd, &readfds))
        {
            if ((new_socket = accept(socketfd, (struct sockaddr *)&serverAddr, (socklen_t *)&addrlen)) < 0)
            {
                perror("accept");
                exit(EXIT_FAILURE);
            }
            // std::cout << "rec:" << "new socket " << new_socket << std::endl;
            kitche_soc.push_back(new_socket);
        }
    }

public:
    IPC_FIXE() {}
    ~IPC_FIXE() {}

    void ipc_init()
    {
        socketfd = socket(AF_INET, SOCK_STREAM, 0);
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(PORT);
        serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
        bind(socketfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr));
        listen(socketfd, 3);
        this->zero_set();
    }

    void send_mess(int sock, std::string mess)
    {
        // std::cout << "rec:"
        //           << "send a message to " << sock << " " << mess << std::endl;
        dprintf(sock, mess.c_str());
    }
    void are_full(std::string mess)
    {
        for (int x = 0; x < this->kitche_soc.size(); x++)
        {
            usleep(1000);
            this->send_mess(this->kitche_soc[x], mess);
        }
    }
    int how_many() {
        return kitche_soc.size();
    }
    int read_mess(std::string *buff)
    {
        this->zero_set();
        this->set_max_socket_set();
        this->do_select();
        int valread;
        int addrlen = sizeof(serverAddr);
        if (FD_ISSET(0, &readfds))
        {
            char buffer[1024];
            if ((valread = read(0, buffer, sizeof(buffer))) != -1)
            {
                buffer[valread] = '\0';
                *buff = buffer;
                return 1;
            }
        }
            for (int x = 0; x < kitche_soc.size(); x++)
            {
                if (FD_ISSET(kitche_soc[x], &readfds))
                {
                    char buffer[1024];
                    if ((valread = read(kitche_soc[x], buffer, sizeof(buffer))) == 0)
                    {
                    }
                    else if (valread != 1)
                {
                    buffer[valread] = '\0';
                    *buff = buffer;
                    *buff = *buff + " " + std::to_string(kitche_soc[x]);
                    if(std::strncmp(buffer, "000", 3) == 0) {
                        // std::cout << "rec: kit died" << std::endl;
                        auto it = std::find(kitche_soc.begin(), kitche_soc.end(), kitche_soc[x]);
                        kitche_soc.erase(it);
                    }
                    return 2;
                }
            }
        }
        *buff = "";
        return 0;
    }
};

class sockets_rec
{
private:
    int test_tot_list(std::vector<std::vector<int>> list)
    {
        int tot = 0;
        for (int x = 0; x < list.size(); x++)
        {
            tot += list[x][2];
        }
        return tot;
    }

    std::vector<std::vector<int>> new_list_pizz()
    {
        std::vector<std::vector<int>> temp;
        int x = 0;
        while (test_tot_list(temp) < this->nb_cooks * 2 && x < order_list.size())
        {
            if (order_list[x][2] > 0)
            {
                std::vector<int> tempori = order_list[x];
                tempori[2] = 1;
                order_list[x][2] -= 1;
                temp.push_back(tempori);
            }
            else
            {
                x++;
            }
        }
        return temp;
    }
    std::vector<int> get_one_pizz()
    {
        std::vector<int> temp;
        // std::cout << "rec get one pizz tot list: " << test_tot_list(order_list) << std::endl;
        if (test_tot_list(order_list) > 0)
        {
            int x;
            for (x = 0; x < order_list.size() && order_list[x][2] == 0; x++);
            if (x > order_list.size())
                return temp;
            temp = order_list[x];
            temp[2] = 1;
            order_list[x][2] -= 1;
        }
        return temp;
    }
    int check_kit()
    {
        // 100 send
        // "10* socket" receive
        // 101 have place
        // 102 no place
        if (ipc.how_many() == 0)
            return -2;
        if (this->res.size() == ipc.how_many())
        {
            for (int x = 0; x < res.size(); x++)
            {
                if (std::strncmp(res[x].c_str(), "101", 3) == 0)
                {
                    // std::cout << "rec int list 101: |" << res[x].c_str() << "|" << std::endl;
                    std::istringstream iss(res[x].c_str());
                    int secondNumber;
                    iss.ignore(256, ' ');
                    iss >> secondNumber;
                    return secondNumber;
                }
            }
            return -1;
            res.clear();
        }
        return 0;
        // O not all received
        // -1 received but all full
        // socket received but not all full
    }

    void handle_command()
    {
        if (test_tot_list(order_list) <= 0)
            return;
        // std::cout << "rec test: " << check_kit() << " " << request << " " << ipc.how_many()  << std::endl;
        if (check_kit() == -2)
        {
            // std::cout << "rec go in -2" << std::endl;
            res.clear();
            request = false;
            create_kit();
            return;
        }
        if (request == false)
        {
            // std::cout << "rec go == false" << std::endl;
            res.clear();
            ipc.are_full("100");
            request = true;
            return;
        }
        if (check_kit() == -1)
        {
            // std::cout << "rec go in -1" << std::endl;
            res.clear();
            request = false;
            create_kit();
            return;
        }
        if (check_kit() != -1 && check_kit() != 0)
        {
            // std::cout << "rec go in != -1" << std::endl;
            request = false;
            int x = check_kit();
            res.clear();
            std::vector<int> temp = get_one_pizz();
            std::string mess = "200 " + std::to_string(temp[0]) + " " + std::to_string(temp[1]) + " " + std::to_string(temp[2]);
            // std::cout << "rec want to sebd: " << mess << std::endl;
            ipc.send_mess(x, mess);
            if (test_tot_list(order_list) > 0)
            {
                // std::cout << "rec add one plus request instant: " << x << std::endl;
                request = true;
                // ipc.send_mess(4, "100");
                // ipc.send_mess(5, "100");
                ipc.are_full("100");
            }
            // std::cout << "rec: a kitchen can have more order sock: " << x << std::endl;
            return;
        }

        // std::cout << "rec: ????? " << res.size() << " " << ipc.how_many() << std::endl;
        return;
    }
    // regina XL x3

    void create_kit()
    {
        std::vector<std::vector<int>> temp = new_list_pizz();
        pid_t pid = fork();
        if (pid == 0)
        {
            sockets_kit kit(mult, nb_cooks, cooldown, temp);
            kit.start_kit();
        }
    }

public:
    IPC_FIXE ipc;
    bool test_kit;
    sockets_rec(int av1, int av2, int av3)
    {
        mult = av1;
        nb_cooks = av2;
        cooldown = av3;
        request = false;
        test_kit = false;
    }
    int nb_cooks;
    int mult;
    int cooldown;
    bool request;
    std::vector<std::vector<int>> order_list;
    std::vector<std::string> res;
    void start_rec()
    {
        ipc.ipc_init();
        while (1)
        {
            std::string mess;
            int x = ipc.read_mess(&mess);
            if (x == 1)
            {
                if (std::strncmp(mess.c_str(), "p", 1) == 0)
                {
                    ipc.are_full("100");
                }
                else if (std::strncmp(mess.c_str(), "status", 6) == 0)
                {
                    ipc.are_full("300");
                }
                else
                {
                    std::vector<std::vector<int>> list_piz = check_commande(mess);
                    for (int x = 0; x < list_piz.size(); x++)
                        order_list.push_back(list_piz[x]);
                }
            }
            else if (x == 2)
            {
                // std::cout << "rec from kit: " << mess << std::endl;
                if (std::strncmp(mess.c_str(), "101", 3) == 0)
                {
                    // std::cout << "rec oui: 101" << std::endl;
                    res.push_back(mess);
                }
                else if (std::strncmp(mess.c_str(), "102", 3) == 0)
                {
                    // std::cout << "rec oui: 102" << std::endl;
                    res.push_back(mess);
                }
                // std::cout << "rec receive: " << mess << std::endl;
            }
            handle_command();
        }
    }
};
