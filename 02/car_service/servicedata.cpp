#include "servicedata.hh"
#include "iostream"//;
using namespace std;

ServiceData::ServiceData()
{

}

ServiceData::~ServiceData()
{

}

bool ServiceData::makeService(const Service &service, int kilometres)
{
    if (services_.count(kilometres) > 0){
        cout << "Error: already serviced with the same kilometres" << endl;
        return false;
    }

    services_[kilometres] = service;
    return true;
}

void ServiceData::print() const
{
    for (const auto& [km, service] : services_)
    {
        cout << "* Kilometeres driven " << km << " until " << service.date_ << endl;
        for (const auto& operation : service.operations_)
        {
            cout << "  --- " << operation << endl;
        }
    }
    cout << ""<< endl;
}

const std::map<int, Service> &ServiceData::getServices() const
{
    return services_;
}
