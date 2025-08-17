#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <chrono>
using namespace std;

class Car {
public:
    Car(int id,string model,string brand,double costPerDay)
        : id(id),model(model),brand(brand),costPerDay(costPerDay),booked(false) {}

    int getId()const{ return id; }
    string getModel()const{ return model; }
    string getBrand()const{ return brand; }
    double getCostPerDay()const{ return costPerDay; }
    bool isBooked()const{ return booked; }
    void book(){ booked = true; }
    void release(){ booked = false; }

private:
    int id;
    string model;
    string brand;
    double costPerDay;
    bool booked;
};

class Customer {
public:
    Customer(string name,string contactNumber,string email)
        : name(name),contactNumber(contactNumber),email(email) {}

    string getName()const{ return name; }
    string getContactNumber()const{ return contactNumber; }
    string getEmail()const{ return email; }

private:
    string name;
    string contactNumber;
    string email;
};

// Utility function to calculate days difference using <chrono>
int daysBetween(string start, string end) {
    int y1, m1, d1, y2, m2, d2;
    char dash;
    stringstream ss1(start), ss2(end);

    ss1 >> y1 >> dash >> m1 >> dash >> d1;
    ss2 >> y2 >> dash >> m2 >> dash >> d2;

    tm startDate = {};
    startDate.tm_year = y1 - 1900;
    startDate.tm_mon = m1 - 1;
    startDate.tm_mday = d1;

    tm endDate = {};
    endDate.tm_year = y2 - 1900;
    endDate.tm_mon = m2 - 1;
    endDate.tm_mday = d2;

    auto start_time = chrono::system_clock::from_time_t(mktime(&startDate));
    auto end_time   = chrono::system_clock::from_time_t(mktime(&endDate));

    auto diff = chrono::duration_cast<chrono::hours>(end_time - start_time).count();
    return (diff / 24) + 1; // +1 so that booking 2023-11-17 to 2023-11-17 counts as 1 day
}

class Rental {
protected:
    Customer customer;
    string startDate;
    string endDate;
    double amount;
private:
    string returnDate;
    double extraAmount;
    virtual void calculateAmount() = 0;
public:
    Rental(Customer customer,string startDate,string endDate)
        : customer(customer),startDate(startDate),endDate(endDate),amount(0),extraAmount(0) {}

    void initialize(){ calculateAmount(); }

    Customer getCustomer()const{ return customer; }
    string getStartDate()const{ return startDate; }
    string getEndDate()const{ return endDate; }
    double getAmount()const{ return amount; }
    double getExtraAmount()const{ return extraAmount; }
    string getReturnDate()const{ return returnDate; }
    void setReturnDate(string date){ returnDate = date; }
    void setExtraAmount(double amount){ extraAmount = amount; }

protected:
    void setAmount(double amt){ amount = amt; }
};

class CarBooking : public Rental {
public:
    CarBooking(Customer customer,Car car,string startDate,string endDate)
        : Rental(customer,startDate,endDate),car(car) {
        initialize();
    }
    Car getCar()const{ return car; }

private:
    Car car;
    void calculateAmount() override {
        int totalDays = daysBetween(startDate, endDate);
        setAmount(totalDays * car.getCostPerDay());
    }
};

class CarBookingSystem {
private:
    vector<Car> cars;
    vector<CarBooking> bookings;

    static string getCurrentDate() {
        return "2025-08-17"; // For demo purposes
    }
public:
    void addCar(Car car){ cars.push_back(car); }

    void displayAvailableCars() {
        cout<<"Available Cars:"<< endl;
        for(const Car& car : cars){
            cout<<"ID:"<<car.getId()<<", Brand:"<<car.getBrand()
                <<", Model:"<<car.getModel()<<", Cost per day: Rs."<<car.getCostPerDay();
            if(car.isBooked()) cout<<" (Booked)";
            else cout<<" (Available for booking)";
            cout<<endl;
        }
        cout<<endl;
    }

    void bookCar(string name,string contactNumber,string email,int carId,string startDate,string endDate) {
        for(Car& car : cars){
            if(car.getId()==carId && !car.isBooked()){
                car.book();
                Customer customer(name, contactNumber, email);
                CarBooking booking(customer, car, startDate, endDate);
                bookings.push_back(booking);
                cout<<"Booking successful! Amount to be paid: Rs."<< booking.getAmount()<<endl;
                cout<<"Please go to the Transaction Section and pay the amount to receive the car."<<endl;
                return;
            }
        }
        cout<<"Car not available for booking."<<endl;
    }

    void returnCar(int carId) {
        for(CarBooking& booking : bookings){
            if(booking.getCar().getId()==carId){
                cout<<"Enter return date (YYYY-MM-DD): ";
                string returnDate;
                cin>>returnDate;
                booking.setReturnDate(returnDate);

                int extraDays = daysBetween(booking.getEndDate(), returnDate) - 1;
                if(extraDays > 0){
                    booking.setExtraAmount(extraDays * booking.getCar().getCostPerDay());
                    double fineAmount = 100.0 + booking.getExtraAmount();
                    cout<<"Car returned late on "<<returnDate<<". Fine to be paid: Rs."<< fineAmount<<endl;
                } else {
                    cout<<"Car returned on time. No fine to be paid."<<endl;
                }

                for(Car& car:cars){
                    if(car.getId()==carId){
                        car.release();
                        break;
                    }
                }
                return;
            }
        }
        cout<<"Car not found, not booked, or already returned."<< endl;
    }
};

int main(){
    CarBookingSystem carSystem;
    carSystem.addCar(Car(1, "Thar", "Mahindra", 1200));
    carSystem.addCar(Car(2, "Innova", "Toyota", 2000));
    carSystem.addCar(Car(3, "XUV100", "Suzuki", 1000));
    carSystem.addCar(Car(4, "Honda City", "Honda", 3200));
    carSystem.addCar(Car(5, "Hatchback", "Hyundai", 4000));
    carSystem.addCar(Car(6, "Focus", "Ford",3000));
    carSystem.addCar(Car(7, "Kia Seltos", "Kia", 1500));
    carSystem.addCar(Car(8, "Altroz", "Tata", 2800));
    carSystem.addCar(Car(9, "F-Type", "Jaguar", 12000));
    carSystem.addCar(Car(10, "Renault KWID", "Renault", 3000));

    cout<<"*** Welcome to Car Rental Service ***"<<endl;
    int ch;
    do {
        cout<<"1. Display available cars"<<endl;
        cout<<"2. Book a car"<<endl;
        cout<<"3. Return a car"<<endl;
        cout<<"4. Exit"<<endl;
        cout<<"Choose an option:"<<endl;
        cin>>ch;
        switch(ch){
            case 1:
                carSystem.displayAvailableCars();
                break;
            case 2: {
                string customerName, contactNumber, email;
                int selectedCarId;
                string startDate, endDate;
                cin.ignore();
                cout<<"Enter your name: ";
                getline(cin, customerName);
                cout<<"Enter your contact number: ";
                getline(cin, contactNumber);
                cout<<"Enter your email: ";
                getline(cin, email);
                cout<<"Enter the car ID you want to book: ";
                cin>>selectedCarId;
                cout<<"Enter start date (YYYY-MM-DD): ";
                cin>>startDate;
                cout<<"Enter end date (YYYY-MM-DD): ";
                cin>>endDate;
                carSystem.bookCar(customerName, contactNumber, email, selectedCarId, startDate, endDate);
                break;
            }
            case 3:{
                int returnCarId;
                cout<<"Enter the car ID you want to return: ";
                cin>>returnCarId;
                carSystem.returnCar(returnCarId);
                break;
            }
            case 4:
                cout<<"Exiting the program."<<endl;
                cout<<"** Thank You for choosing us. **"<<endl;
                break;
            default:
                cout<<"Invalid choice. Please try again."<< endl;
                break;
        }
    } while (ch != 4);
}

