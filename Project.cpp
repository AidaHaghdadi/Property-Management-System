#include <iostream>
using namespace std;

class Property 
{
public:
    string name;
    string address;
    int yearBuilt;
    float area;
    float price;
    bool isForSale;
    bool isResidential;

    Property() 
    {
        name = "Unknown";
        address = "Unknown";
        yearBuilt = 0;
        area = 0.0;
        price = 0.0;
        isForSale = true;
        isResidential = true;
    }
};

class ResidentialProperty : public Property 
{
public:
    bool hasParking;
    bool isFurnished;
    string type; // "Villa" or "Apartment"

    ResidentialProperty() : Property ()
    {
        hasParking = true;
        isFurnished = true;
        type = "Unknown";
    }
};

class CommercialProperty : public Property 
{
public:
    CommercialProperty() : Property() {}
};

class User 
{
public:
    string name;
    float accountBalance;

    User() 
    {
        name = "Unknown";
        accountBalance = 0.0;
    }
};

class Customer : public User 
{
    
public:
    Customer() : User() {}

    void topUpBalance ( float &amount ) 
    {
        accountBalance += amount;
    }

    void buyProperty ( Property properties[], int &propertyCount, int index )
    {
        if  ( index >= 0 && index < propertyCount ) 
        {
            if ( accountBalance >= properties[index].price ) 
            {
                accountBalance -= properties[index].price;
                
                cout << "Property bought successfully." << endl;
                cout << "Remaining balance: " << accountBalance << endl;
                
            } else {
                cout << "Insufficient balance." << endl;
            }
        } else {
            cout << "Invalid property index." << endl;
        }
    }

    void rentProperty ( Property properties[], int &propertyCount, int index, float deposit )
    // deposit = رهن 
    {
        if ( index >= 0 && index < propertyCount ) 
        {
            float rentPrice;
            rentPrice = properties[index].price - (deposit / 10 * 2);
            if (accountBalance >= rentPrice) 
            {
                accountBalance -= rentPrice;
                cout << "Property rented successfully." << endl;
                cout << "Remaining balance: " << accountBalance << endl;
            } else {
                cout << "Insufficient balance." << endl;
            }
        } else {
            cout << "Invalid property index." << endl;
        }
    }
};

class Advisor : public User 
{
public:
    Advisor() : User() {}

    void addProperty ( Property properties[], int &propertyCount, Property newProperty ) 
    {
        if ( propertyCount < 100 )
        {
            properties[propertyCount] = newProperty;
            propertyCount++;
            cout << "Property added successfully." << endl;
            for ( int i = 0; i < propertyCount; i++ )
            {
                cout << "Property" <<  i + 1 << " : " << endl;
                cout << " Property Name : " << properties[i].name << endl;
                cout << " Property Address : " << properties[i].address << endl;
                cout << " Property year of built : " << properties[i].yearBuilt << endl;
                cout << " Property Area : " << properties[i].area << " sq.meters" << endl;
                cout << " Property Price : " << properties[i].price << " Toman " << endl;
                cout << " Property Statusse : " << (properties[i].isForSale ? "For Sale" : "For Rent") << ", " 
                    << (properties[i].isResidential ? "Residential" : "Commercial") << endl;
            }
        }
        else {
            cout << " Cannot add more properties. Array is full! " << endl;
        }
    }

    void removeProperty ( Property properties[], int &propertyCount, int index ) 
    {
        for (int i = index; i < propertyCount; ++i) 
        {
            properties[i] = properties[i + 1];
        }
        propertyCount--;
        cout << "Property removed successfully." << endl;
        for ( int i = 0; i < propertyCount; i++ )
        {
        cout << "Property" <<  i + 1 << " : " << endl;
        cout << " Property Name : " << properties[i].name << endl;
        cout << " Property Address : " << properties[i].address << endl;
        cout << " Property year of built : " << properties[i].yearBuilt << endl;
        cout << " Property Area : " << properties[i].area << " sq.meters" << endl;
        cout << " Property Price : " << properties[i].price << " Toman " << endl;
        cout << " Property Statusse : " << (properties[i].isForSale ? "For Sale" : "For Rent") << ", " 
            << (properties[i].isResidential ? "Residential" : "Commercial") << endl;
        }
    }

    void editProperty ( Property &property, string name, string address, int yearBuilt, float area, float price ) 
    {
        property.name = name;
        property.address = address;
        property.yearBuilt = yearBuilt;
        property.area = area;
        property.price = price;
        cout << "Property edited successfully." << endl;
    }
};

void displayProperties ( Property properties[], int propertyCount ) 
{
    for ( int i = 0; i < propertyCount; i++ ) 
    {
        cout << "Property" <<  i + 1 << " : " << endl;
        cout << " Property Name : " << properties[i].name << endl;
        cout << " Property Address : " << properties[i].address << endl;
        cout << " Property year of built : " << properties[i].yearBuilt << endl;
        cout << " Property Area : " << properties[i].area << " sq.meters" << endl;
        cout << " Property Price : " << properties[i].price << " Toman " << endl;
        cout << " Property Statusse : " << (properties[i].isForSale ? "For Sale" : "For Rent") << ", " 
            << (properties[i].isResidential ? "Residential" : "Commercial") << endl;
    }
}

void searchProperties ( Property properties[], int propertyCount, bool isResidential, float minPrice, float maxPrice, bool isForSale ) 
{
    for ( int i = 0; i < propertyCount; i++ ) 
    {
        if ( properties[i].isResidential == isResidential &&
            properties[i].price >= minPrice && 
            properties[i].price <= maxPrice && 
            properties[i].isForSale == isForSale ) 
        {
            cout << "Property" <<  i + 1 << " : " << endl;
            cout << " Property Name : " << properties[i].name << endl;
            cout << " Property Address : " << properties[i].address << endl;
            cout << " Property year of built : " << properties[i].yearBuilt << endl;
            cout << " Property Area : " << properties[i].area << " sq.meters" << endl;
            cout << " Property Price : " << properties[i].price << " Toman " << endl;
            cout << " Property Statusse : " << (properties[i].isForSale ? "For Sale" : "For Rent") << ", " 
                << (properties[i].isResidential ? "Residential" : "Commercial") << endl;
        }
    }
}


bool customerMenu( Customer &customer, Property properties[], int &propertyCount) 
{
    int choice;
    
    do { 
        cout << "Customer Menu:" << endl;
        cout << "1. View all properties" << endl;
        cout << "2. Search properties" << endl;
        cout << "3. Add account balance" << endl;
        cout << "4. Buy property" << endl;
        cout << "5. Rent property" << endl;
        cout << "6. Return to main menu"  << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) 
        {
        case 1:
        {
            displayProperties ( properties, propertyCount );
            break;
        }
        case 2: 
        {
            bool isResidential;
            float minPrice, maxPrice;
            bool isForSale;
            cout << "Enter 1 for Residential, 0 for Commercial: ";
            cin >> isResidential;
            cout << "Enter min price: ";
            cin >> minPrice;
            cout << "Enter max price: ";
            cin >> maxPrice;
            cout << "Enter 1 for Sale, 0 for Rent: ";
            cin >> isForSale;
            searchProperties ( properties, propertyCount, isResidential, minPrice, maxPrice, isForSale );
            break;
        }
        case 3:
        {
            float amount;
            cout << " Enter the charge amount you want : ";
            cin >> amount;
            customer.topUpBalance ( amount );
            cout << " Your account balance after charging : " << customer.accountBalance << endl;
            break;
        }
        case 4: 
        {
            int index;
            cout << "Enter property number to buy: ";
            cin >> index;
            cout << "You entered index: " << index << endl;
            customer.buyProperty ( properties, propertyCount, index - 1 );
            break;
        }
        case 5: 
        {
            int index;
            float deposit;
            cout << "Enter property number to rent: ";
            cin >> index;
            cout << "You entered index: " << index << endl;
            cout << "Enter deposit amount: ";
            cin >> deposit;
            customer.rentProperty ( properties, propertyCount, index - 1, deposit );
            break;
        }
        case 6:
        {
            return true; // Return to main menu
        }
        default:
            cout << "Invalid choice. Please try again." << endl;
        }

    } while (true);
}

bool advisorMenu ( Advisor &advisor, Property properties[], int &propertyCount ) 
{
    int choice;
    do {
        cout << "Advisor Menu:" << endl;
        cout << "1. Add property" << endl;
        cout << "2. View all properties" << endl;
        cout << "3. Remove property" << endl;
        cout << "4. Edit property" << endl;
        cout << "5. Return to main menu"  << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) 
        {
        case 1: 
        {
            Property newProperty;
            string newName;
            cout << "Enter property details:" << endl;
            cout << "Name: ";
            cin >> newName;
            string newAddress;
            cout << "Address: ";
            cin >> newAddress;
            int newYearBuilt;
            cout << "Year Built: ";
            cin >> newYearBuilt;
            float newArea;
            cout << "Area: ";
            cin >> newArea;
            float newPrice;
            cout << "Price: ";
            cin >> newPrice;
            bool newIsForSale;
            cout << "For Sale (1) or For Rent (0): ";
            cin >> newIsForSale;
            bool newisResidential;
            cout << "Residential (1) or Commercial (0): ";
            cin >> newisResidential;
            if ( newisResidential ) 
            {
                ResidentialProperty residentialProperty;
                residentialProperty.name = newName;
                residentialProperty.address = newAddress;
                residentialProperty.yearBuilt = newYearBuilt;
                residentialProperty.area = newArea;
                residentialProperty.price = newPrice;
                residentialProperty.isForSale = newIsForSale;
                residentialProperty.isResidential = newisResidential;
                cout << "Enter (1) for Villa, (0) for Apartment: ";
                int type;
                cin >> type;
                residentialProperty.type = (type == 1) ? "Villa" : "Apartment";
                cout << "Has Parking (1 for Yes, 0 for No) : ";
                cin >> residentialProperty.hasParking;
                cout << "Is Furnished (1 for Yes, 0 for No) : ";
                cin >> residentialProperty.isFurnished;
                newProperty = residentialProperty;
            }
            advisor.addProperty ( properties, propertyCount, newProperty );
            break;
        }
        case 2:
        {
            displayProperties ( properties, propertyCount );
            break;
        }
        case 3: 
        {
            int index;
            cout << "Enter property number to remove: ";
            cin >> index;
            cout << "You entered index: " << index << endl;
            if ( index > 0 && index <= propertyCount ) 
            {
                advisor.removeProperty(  properties, propertyCount, index - 1 );
            } else {
                cout << "Invalid property number." << endl;
            }
            break;
        }
        case 4: 
        {
            int index;
            cout << "Enter property number to edit: ";
            cin >> index;
            cout << "You entered index: " << index << endl;
            if ( index > 0 && index <= propertyCount ) 
            {
                Property &property = properties[index - 1];
                string newName, newAddress;
                int newYearBuilt;
                float newArea, newPrice;

                cout << "Enter new details: " << endl;
                cout << "Name: ";
                cin >> newName;
                cout << "Address: ";
                cin >> newAddress;
                cout << "Year Built: ";
                cin >> newYearBuilt;
                cout << "Area: ";
                cin >> newArea;
                cout << "Price: ";
                cin >> newPrice;

                advisor.editProperty ( property, newName, newAddress, newYearBuilt, newArea, newPrice );
            } else {
                cout << "Invalid property number.\n";
            }
            break;
        }
        case 5:
        {
            return true; // Return to main menu
        }
        default:
            cout << "Invalid choice. Please try again." << endl;
        }

    } while (true);
}

int main() 
{
    Property properties[100]; // maximum 100 properties
    int propertyCount = 0; 

    Customer customer;
    Advisor advisor;

    int choice; 
    do {
        cout << "Main Menu:" << endl;
        cout << "1. Customer Menu" << endl;
        cout << "2. Advisor Menu" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) 
        {
        case 1:
            if ( customerMenu ( customer, properties, propertyCount ) ) 
            {
                continue; // Return to main menu
            }
            break;
        case 2:
            if ( advisorMenu ( advisor, properties, propertyCount ) ) 
            {
                continue; // Return to main menu
            }
            break;
        case 3:
        {
            cout << "Exiting the program." << endl;
            return 0;
        }
        default:
            cout << "Invalid choice. Please try again." << endl;
        }

    } while (true);

    return 0;
}