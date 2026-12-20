#pragma once
#include "person.h"

class Supermanager : public Person {
public:
    Supermanager(const string& username, const string& password,
        const string& name = "", const string& phone = "")
        : Person(username, password, "admin", name, phone) {
    }

    //º¯ÊýÖØÐ´
    void showuser() override;
    void showMenu() override;
    void run(MainMenumanage& sys) override;

    void showcleanlogmenu();
};