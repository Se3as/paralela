#pragma once

class Semaforo {
public:
    Semaforo( int = 0);
    ~Semaforo();
    
    int Signal();
    int Wait();
private:
    int id;
};