#pragma once
#include "Resource.hpp"

//cmake -S . -B build && cmake --build build && ./build/zad1 && ./build/zad2

class ResourceManager
{
    public:
        ResourceManager(){ // konstruktor domyslny
            r = new Resource();
        }

        ~ResourceManager(){ // destruktor
            delete r;
        }

        ResourceManager(const ResourceManager& oryginal){ // konstruktor kopiujacy
            r = new Resource(*oryginal.r);
        }

        ResourceManager& operator=(const ResourceManager& oryginal){  // kopiujacy operator przypisania
            if (this != &oryginal)
            {
                delete r;
                r = new Resource(*oryginal.r);
            }
            return *this;
        }

        // ResourceManager& operator=(const ResourceManager&& oryginal) { } = default;

        double get(){
            return r->get();
        }

    private:
        Resource* r;
};
