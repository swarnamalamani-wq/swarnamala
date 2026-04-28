#include <iostream>
#include <iomanip>
#include <fstream>
#include <stdexcept>
using namespace std;
inline double childCost(double price)
{
    return price * 0.5;
}
class Person
{
protected:
    int id;
    string name;

public:
    virtual void display(){}
};
class Customer : public Person
{
private:
    int age;
    string email;

public:

    Customer()
    {
        cout<<"Customer Object Created\n";
    }

    ~Customer()
    {
        cout<<"Customer Object Destroyed\n";
    }

    void createProfile()
    {
        cout<<"\nEnter Customer ID: ";
        cin>>id;

        cout<<"Enter Name: ";
        cin>>name;

        cout<<"Enter Age: ";
        cin>>age;

        cout<<"Enter Email: ";
        cin>>email;
    }

    void display()
    {
        cout<<left<<setw(10)<<id
            <<setw(15)<<name
            <<setw(10)<<age
            <<setw(20)<<email<<endl;
    }
};
class Tour
{
public:

    int tourID;
    string destination;
    int duration;
    double price;
    int availability;
    double discount;

    Tour(){}

    Tour(int id,string dest,int dur,double p,int avail,double disc)
    {
        tourID=id;
        destination=dest;
        duration=dur;
        price=p;
        availability=avail;
        discount=disc;
    }
    double calculateCost(int adults)
    {
        return adults * price;
    }

    double calculateCost(int adults,int children)
    {
        double total=(adults*price)+(children*childCost(price));
        return total-(total*discount/100);
    }
    friend void showTourFriend(Tour t);
};
void showTourFriend(Tour t)
{
    cout<<left<<setw(10)<<t.tourID
        <<setw(15)<<t.destination
        <<setw(10)<<t.duration
        <<setw(10)<<t.price
        <<setw(10)<<t.availability
        <<setw(10)<<t.discount<<endl;
}
class IndividualTour : public Tour
{
public:
    void type()
    {
        cout<<"Individual Tour Package\n";
    }
};
class BundledTour : public Tour
{
public:
    void type()
    {
        cout<<"Bundled Tour Package\n";
    }
};
 class Booking
{
public:

    static int count;

    int bookingID;
    int tourID;
    int adults;
    int children;
    double cost;
    string paymentStatus;

    Booking()
    {
        bookingID=0;
    }

    Booking(int tid,int a,int c,double co)
    {
        bookingID=++count;
        tourID=tid;
        adults=a;
        children=c;
        cost=co;
        paymentStatus="Pending";
    }

    static void showTotalBookings()
    {
        cout<<"Total Bookings: "<<count<<endl;
    }
};

int Booking::count=0;
class Payment
{
public:

    virtual void process()
    {
        cout<<"Processing Payment...\n";
    }

    void confirm()
    {
        cout<<"Payment Confirmed\n";
    }

    void refund()
    {
        cout<<"Refund Successful\n";
    }
};
class PaymentApp : public Payment
{
public:

    void process()
    {
        cout<<"Payment Processing via Online Gateway\n";
    }
};
class TourBookingSystem
{

private:

    Tour tours[20];
    Booking bookings[50];

    int tourCount=0;
    int bookingCount=0;

    Customer customer;

public:
bool customerLogin()
{
    int cid;
    string pass;

    cout<<"\nCUSTOMER LOGIN\n";

    cout<<"Enter Customer ID: ";
    cin>>cid;

    cout<<"Enter Password: ";
    cin>>pass;

    if(pass=="729")
    {
        throw runtime_error("Invalid Login");
        cout<<"Login Successful\n";
        return true;
    }
    else
    {
        cout<<"Invalid Login\n";
        return false;
    }
}
void addTour()
{

    int type;

    cout<<"\nSelect Tour Type\n";
    cout<<"1 Individual Tour\n";
    cout<<"2 Bundled Tour\n";
    cout<<"Enter Choice: ";
    cin>>type;

    if(type==1)
    {
        IndividualTour t;
        t.type();
    }
    else if(type==2)
    {
        BundledTour t;
        t.type();
    }

    cout<<"\nEnter Tour ID: ";
    cin>>tours[tourCount].tourID;

    cout<<"Enter Destination: ";
    cin>>tours[tourCount].destination;

    cout<<"Enter Duration: ";
    cin>>tours[tourCount].duration;

    cout<<"Enter Price: ";
    cin>>tours[tourCount].price;

    cout<<"Enter Availability: ";
    cin>>tours[tourCount].availability;

    cout<<"Enter Discount: ";
    cin>>tours[tourCount].discount;


    ofstream file("tours.txt",ios::app);
    if(!file)
    {
      throw runtime_error("Error opening tours file");
    }
    file<<tours[tourCount].tourID<<" "
        <<tours[tourCount].destination<<" "
        <<tours[tourCount].duration<<" "
        <<tours[tourCount].price<<" "
        <<tours[tourCount].availability<<" "
        <<tours[tourCount].discount<<endl;
    file.close();

    tourCount++;

    cout<<"Tour Added Successfully\n";

}
void viewTours()
{
    cout<<"\nAVAILABLE TOURS\n";

    cout<<left<<setw(10)<<"TourID"
        <<setw(15)<<"Destination"
        <<setw(10)<<"Days"
        <<setw(10)<<"Price"
        <<setw(10)<<"Seats"
        <<setw(10)<<"Discount"<<endl;

    cout<<"----------------------------------------------------------\n";

    for(int i=0;i<tourCount;i++)
    {
        showTourFriend(tours[i]);
    }
}
void createProfile()
{
    customer.createProfile();
}

void viewProfile()
{
    cout<<"\nCUSTOMER PROFILE\n";

    cout<<left<<setw(10)<<"ID"
        <<setw(15)<<"Name"
        <<setw(10)<<"Age"
        <<setw(20)<<"Email"<<endl;

    cout<<"-------------------------------------------------\n";

    Customer *ptr=&customer;
    ptr->display();
}
void bookTour()
{
    int id,adults,children;

    cout<<"Enter Tour ID: ";
    cin>>id;

    cout<<"Adults: ";
    cin>>adults;

    cout<<"Children: ";
    cin>>children;

    for(int i=0;i<tourCount;i++)
    {
        if(tours[i].tourID==id)
        {
            if(tours[i].availability == 0)
            {
               throw runtime_error("Tour is Full");
            }
            double cost=tours[i].calculateCost(adults,children);

            Booking *b=new Booking(id,adults,children,cost);

            bookings[bookingCount]=*b;

            delete b;

            bookingCount++;

            cout<<"Booking Created Successfully\n";


            ofstream file("booking.txt",ios::app);
            if(!file)
            {
               throw runtime_error("Error opening booking file");
            }
            file<<"BookingID "<<Booking::count<<" Cost "<<cost<<endl;
            file.close();

            return;
        }
    }

    throw runtime_error("Booking ID not found");
}
void updateBooking()
{
    int id;

    cout<<"Enter Booking ID to Update: ";
    cin>>id;

    for(int i=0;i<bookingCount;i++)
    {
        if(bookings[i].bookingID==id)
        {
            cout<<"New Adults: ";
            cin>>bookings[i].adults;

            cout<<"New Children: ";
            cin>>bookings[i].children;

            cout<<"Booking Updated Successfully\n";
            return;
        }
    }

    throw runtime_error("Booking ID not found");
}


void cancelBooking()
{
    int id;

    cout<<"Enter Booking ID to Cancel: ";
    cin>>id;

    for(int i=0;i<bookingCount;i++)
    {
        if(bookings[i].bookingID==id)
        {
            bookings[i].paymentStatus="Cancelled";

            cout<<"Booking Cancelled Successfully\n";
            return;
        }
    }
    throw runtime_error("Booking ID not found");
}
void paymentGateway()
{
    PaymentApp p;

    int id;

    cout<<"Enter Booking ID for Payment: ";
    cin>>id;

    for(int i=0;i<bookingCount;i++)
    {
        if(bookings[i].bookingID==id)
        {

            int option;

            cout<<"\nSelect Payment Method\n";
            cout<<"1 UPI\n";
            cout<<"2 Debit Card\n";
            cout<<"3 Credit Card\n";
            cout<<"4 Net Banking\n";

            cin>>option;

            if(option==1) cout<<"Processing UPI Payment\n";
            else if(option==2) cout<<"Processing Debit Card Payment\n";
            else if(option==3) cout<<"Processing Credit Card Payment\n";
            else if(option==4) cout<<"Processing Net Banking Payment\n";

            p.process();
            p.confirm();

            bookings[i].paymentStatus="Paid";

            cout<<"Payment Process Completed Successfully\n";
            return;
        }
    }
}
void bookingHistory()
{
    cout<<"\nBOOKING HISTORY\n";

    cout<<left<<setw(10)<<"BookID"
        <<setw(10)<<"TourID"
        <<setw(10)<<"Adults"
        <<setw(10)<<"Child"
        <<setw(10)<<"Cost"
        <<setw(15)<<"Payment"<<endl;

    cout<<"------------------------------------------------------\n";

    for(int i=0;i<bookingCount;i++)
    {
        cout<<left<<setw(10)<<bookings[i].bookingID
            <<setw(10)<<bookings[i].tourID
            <<setw(10)<<bookings[i].adults
            <<setw(10)<<bookings[i].children
            <<setw(10)<<bookings[i].cost
            <<setw(15)<<bookings[i].paymentStatus<<endl;
    }

    Booking::showTotalBookings();
}

};
int main()
{

    TourBookingSystem system;

    int choice;

    while(true)
    {
        try{
        cout<<"\nSMART TOUR BOOKING SYSTEM\n";
        cout<<"1 Admin Login\n";
        cout<<"2 Customer Login\n";
        cout<<"3 Exit\n";

        cout<<"Enter Choice: ";
        cin>>choice;

        if(choice==1)
        {

            string user,pass;

            cout<<"Username: ";
            cin>>user;

            cout<<"Password: ";
            cin>>pass;

            if(user=="admin" && pass=="123")
            {

                cout<<"Login Successful\n";

                int ch;

                do{

                cout<<"\nADMIN MENU\n";
                cout<<"1 Add Tour\n";
                cout<<"2 View Tour\n";
                cout<<"3 Logout\n";

                cout<<"Enter Choice: ";
                cin>>ch;

                if(ch==1) system.addTour();
                else if(ch==2) system.viewTours();

                }while(ch!=3);

            }

            else
            {
                cout<<"Invalid Login\n";
            }

        }

        else if(choice==2)
        {

            if(system.customerLogin())
            {

            system.createProfile();

            int ch;

            do{

            cout<<"\nCUSTOMER MENU\n";
            cout<<"1 View Profile\n";
            cout<<"2 View Tours\n";
            cout<<"3 Book Tour\n";
            cout<<"4 Update Booking\n";
            cout<<"5 Cancel Booking\n";
            cout<<"6 Payment Gateway\n";
            cout<<"7 Booking History\n";
            cout<<"8 Exit\n";

            cout<<"Enter Choice: ";
            cin>>ch;

            if(ch==1) system.viewProfile();
            else if(ch==2) system.viewTours();
            else if(ch==3) system.bookTour();
            else if(ch==4) system.updateBooking();
            else if(ch==5) system.cancelBooking();
            else if(ch==6) system.paymentGateway();
            else if(ch==7) system.bookingHistory();

            }while(ch!=8);

            }

        }

        else if(choice==3)
        {
            cout<<"\nThank You for Using Smart Tour Booking System\n";
            break;
        }
        }
        catch(exception &e)
       {
           cout<<"Error: "<<e.what()<<endl;
        }

    }

    return 0;
}
