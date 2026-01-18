#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

class Entry{
protected:
    double amount;
    string date;
public:
    Entry(){
        amount = 0; date = "";
    }
    Entry(double am ,string d){
        amount=am;
        date=d;
    }
    void setAmount(double am){
        amount=am;
    }
    double getAmount(){
        return amount;
    }
    void setDate(string d){
        date=d;
    }
    string getDate(){
        return date;
    }

};

class Income:public Entry{
    string source;
 public:
     Income() : Entry(){
         source = "";
         }

     Income(double am , string d , string s):Entry(am,d){
         source=s;
     }
     void setSource(string s){
         source=s;
     }
     string getSource(){
         return source;
     }
};

class Expense:public Entry{
    string category;
 public:
     Expense() : Entry(){
           category = "";
     }
     Expense(double am , string d , string c):Entry(am,d){
         category=c;
     }
     void setCategory(string c){
         category=c;
     }
     string getCategory(){
         return category;
     }
};
class Budget{
    string category;
    double limit;
    public:
    Budget() {
        category = "";
        limit = 0;
}

    Budget(string c,double l){
        category=c;
        limit=l;
    }
    void setCategory(string c){
        category=c;
    }
    string getCategory(){
        return category;
    }
    void setLimit(double l){
        limit=l;
    }
    double getLimit(){
        return limit;
    }
};
class Maneger{
    Income* incomeArr;
    int incomeSize;
    int incomeCapacity;

    Expense* expenseArr;
    int expenseSize;
    int expenseCapacity;

    Budget* budgetArr;
    int budgetSize;
    int budgetCapacity;

    string categories[100];
    int categoriesSize = 0;


 public:
    Maneger(){
        incomeCapacity=5;
        incomeSize=0;
        incomeArr= new Income[incomeCapacity];

        expenseCapacity=5;
        expenseSize=0;
        expenseArr= new Expense[expenseCapacity];

        budgetCapacity=5;
        budgetSize=0;
        budgetArr= new Budget[budgetCapacity];


    }
    ~Maneger(){
    delete[] incomeArr;
    delete[] expenseArr;
    delete[] budgetArr;
    }

    void resizeIncomeArr(){
            incomeCapacity*=2;
            Income* temp= new Income[incomeCapacity];
            for(int i=0 ; i<incomeSize ; i++){
                temp[i]=incomeArr[i];
                }
                delete[] incomeArr;
                incomeArr=temp;

    }
    void resizeExpenseArr(){
            expenseCapacity*=2;
            Expense* temp= new Expense[expenseCapacity];
            for(int i=0 ; i<expenseSize ; i++){
                temp[i]=expenseArr[i];
                }
                delete[] expenseArr;
                expenseArr=temp;

    }
    void resizeBudgetArr(){
            budgetCapacity*=2;
            Budget* temp= new Budget[budgetCapacity];
            for(int i=0 ; i<budgetSize ; i++){
                temp[i]=budgetArr[i];
                }
                delete[] budgetArr;
                budgetArr=temp;

    }

    double readPositiveDouble(string msg){
        double x;

        while(true){
            cout << msg;
            cin >> x;

            if(cin.fail()){
            cin.clear();
            cin.ignore(1000,'\n');
            cout << "Invalid input. Enter a positive number.\n";
            continue;
            }

            if(x > 0) {
                cin.ignore(1000,'\n');
                return x;
            }
            cout << "Invalid input. Enter a positive number.\n";
        }
    }

    string readValidDate(string msg) {
    string date;
        while (true) {
            cout << msg;
            cin >> date;

            if (date.length() != 10 || date[2] != '-' || date[5] != '-') {
                cout << "Invalid format. Use DD-MM-YYYY.\n";
                continue;
            }

            if (!isdigit(date[0]) || !isdigit(date[1]) ||
                !isdigit(date[3]) || !isdigit(date[4]) ||
                !isdigit(date[6]) || !isdigit(date[7]) ||
                !isdigit(date[8]) || !isdigit(date[9])) {
                cout << "Invalid date. Only numbers allowed.\n";
                continue;
            }

            int day = (date[0]-'0')*10 + (date[1]-'0');
            int month = (date[3]-'0')*10 + (date[4]-'0');
            int year = (date[6]-'0')*1000 + (date[7]-'0')*100 + (date[8]-'0')*10 + (date[9]-'0');

            if (day < 1 || day > 31 || month < 1 || month > 12 || year < 1) {
                cout << "Invalid date values.\n";
                continue;
            }

            return date;
        }
    }

    string readNonEmptyString(string msg) {
    string s;
    while (true) {
        cout << msg;
        cin.ignore();
        getline(cin, s);

        if (s.empty()) {
            cout << "Invalid input. Enter a non-empty string.\n";
            continue;
        }

        if (isdigit(s[0])) {
            cout << "Invalid input. String cannot start with a number.\n";
            continue;
        }

        return s;
    }
}

string chooseCategory() {
    while (true) {
        cout << "Select category:\n";
        for (int i = 0; i < categoriesSize; i++) {
            cout << i + 1 << ". " << categories[i] << "\n";
        }
        cout << categoriesSize + 1 << ". Add new category\n";

        int choice;
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid choice. Please enter a valid choice.\n";
            continue;
        }


        if (choice >= 1 && choice <= categoriesSize) {
            return categories[choice - 1];
        }

        else if (choice == categoriesSize + 1) {
            string newCat = readNonEmptyString("Enter new category name: ");

            char setBudgetNow;
            cout << "Do you want to set a budget for this category now? (y/n): ";
            cin >> setBudgetNow;

            if (setBudgetNow == 'y' || setBudgetNow == 'Y') {
                double limit = readPositiveDouble("Enter the limit: ");

                budgetArr[budgetSize] = Budget(newCat, limit);
                budgetSize++;
                categories[categoriesSize] = newCat;
                categoriesSize++;
                saveBudget();
            }
            else {
                cout << "Category will be used for this expense only. No budget is set.\n";

            }

            return newCat;
        }
        else {
            cout << "Invalid choice. Please try again.\n";
        }
    }
}


    void addIncome()
    {
        if(incomeSize == incomeCapacity){
            resizeIncomeArr();
            }
            double am = readPositiveDouble("Enter the amount: ");
            string date = readValidDate("Enter the date (DD-MM-YYYY): ");
            string source = readNonEmptyString("Enter the source: ");

            incomeArr[incomeSize]=Income(am,date,source);
            incomeSize++;
            saveIncome();
    }

   void addExpense() {
    if(expenseSize == expenseCapacity){
        resizeExpenseArr();
    }

    double am = readPositiveDouble("Enter the amount: ");
    string date = readValidDate("Enter new date (DD-MM-YYYY): ");
    string category = chooseCategory();

    double totalExpense = 0;
    for(int i=0; i<expenseSize; i++){
        totalExpense += expenseArr[i].getAmount();
    }

    double totalIncome = 0;
    for(int i=0; i<incomeSize; i++){
        totalIncome += incomeArr[i].getAmount();
    }

    double newTotalExpense = totalExpense + am;

    if(newTotalExpense > totalIncome){
        cout << "Warning: Adding this expense will make total expenses (" << newTotalExpense
             << ") exceed total income (" << totalIncome << ").\n";
        char confirm;
        cout << "Do you still want to add this expense? (y): ";
        cin >> confirm;
        if(confirm != 'y' && confirm != 'Y'){
            cout << "Expense not added in budget.\n";
            return;
        }
    }
    else if(newTotalExpense == totalIncome){
        cout << "Warning: Expenses are exactly equal to total income after this addition.\n";
    }
    else if(newTotalExpense >= 0.9 * totalIncome){
        cout << "Warning: Expenses are close to total income (>=90%) after this addition.\n";
    }

    expenseArr[expenseSize] = Expense(am, date, category);
    expenseSize++;

    for(int i=0 ; i<budgetSize ; i++){
        if(budgetArr[i].getCategory() == category){
            double totalCatExpense = 0;
            for(int j=0; j<expenseSize; j++){
                if(expenseArr[j].getCategory() == category){
                    totalCatExpense += expenseArr[j].getAmount();
                }
            }
            if(totalCatExpense >= budgetArr[i].getLimit()){
                cout << "Warning: Budget exceeded for " << category << "\n";
            }
            else if(totalCatExpense >= 0.8 * budgetArr[i].getLimit()){
                cout << "Warning: You reached 80% of " << category << " budget\n";
            }
        }
    }

    cout << "Expense added successfully.\n";
    saveExpense();
}


    void setBudget(){
        if(budgetSize == budgetCapacity){
            resizeBudgetArr();
        }
        double limit;
        string category = readNonEmptyString("Enter the category: ");

        for(int i = 0; i < budgetSize; i++){
            if(budgetArr[i].getCategory() == category){
                cout << "Budget already exists for this category.\n";
                return;
            }
        }


        bool found = false;
        for (int i = 0; i < categoriesSize; i++) {
            if (categories[i] == category) {
                found = true;
                break;
            }
        }

        if (!found) {
            categories[categoriesSize] = category;
            categoriesSize++;
        } else {
            cout << "Category already exists. Using existing one.\n";
        }

        cout<<"Enter the limit: ";
        cin>>limit;
        budgetArr[budgetSize]=Budget(category,limit);
        budgetSize++;
        cout << "Budget set for category: " << category << " with limit: " << limit << "\n";
        saveBudget();

    }
    double viewIncome(){
        double total=0;
         if(incomeSize==0){
             cout<<"No Incomes found. \n";
             return 0;
         }
         cout<<"---------------Incomes------------------\n";
         for(int i=0 ; i<incomeSize ; i++){

                cout<<"ID: "<<i+1<<"\n";
                cout<<"Date: "<<incomeArr[i].getDate()<<"\n";
                cout<<"Amount: "<<incomeArr[i].getAmount()<<"\n";
                cout<<"Source: "<<incomeArr[i].getSource()<<"\n";
                total+=incomeArr[i].getAmount();
                cout<<"----------------------------------------\n";
         }
          cout<<"Total Income : "<<total<<"\n";
          return total;
    }
    double viewExpense(){
        double total=0;
        if(expenseSize==0){
             cout<<"No Expenses found. \n";
             return 0;
         }
        cout<<"---------------Expenses------------------\n";
         for(int i=0 ; i<expenseSize ; i++){
                cout<<"ID :"<<i+1<<"\n";
                cout<<"Date: "<<expenseArr[i].getDate()<<"\n";
                cout<<"Amount: "<<expenseArr[i].getAmount()<<"\n";
                cout<<"Category: "<<expenseArr[i].getCategory()<<"\n";
                total+=expenseArr[i].getAmount();
                cout<<"----------------------------------------\n";
         }
         cout<<"Total Expense : "<<total<<"\n";
         return total;
    }
    void viewBudget(){
         if(budgetSize==0){
             cout<<"No budget found. \n";
             return;
         }
         cout<<"---------------Budgets------------------\n";
         for(int i=0 ; i<budgetSize ; i++){

                cout<<"ID: "<<i+1<<"\n";
                cout<<"Category: "<<budgetArr[i].getCategory()<<"\n";
                cout<<"Limit: "<<budgetArr[i].getLimit()<<"\n";
                cout<<"----------------------------------------\n";
         }
    }

    void updateIncome(){
        viewIncome();
        if(incomeSize==0){
             cout<<"No Incomes found. \n";
             return;
         }
         int id;
         while(true){
             cout << "Enter income ID to update: ";
            if (!(cin >> id)) {
                cout << "Invalid ID. Please try again.\n";
                cin.clear();
                cin.ignore(1000, '\n');
            }

             id--;

             if(id >= 0 && id < incomeSize){
                break;
             }

         }
         double am = readPositiveDouble("Enter the amount: ");
         string date = readValidDate("Enter new date (DD-MM-YYYY): ");
         string source = readNonEmptyString("Enter new source: ");

         incomeArr[id].setAmount(am);
         incomeArr[id].setDate(date);
         incomeArr[id].setSource(source);
         cout<<"Income of id "<<id+1<<" updated successfully.\n";
         saveIncome();

    }

    void updateExpense(){
        viewExpense();
        if(expenseSize==0){
             cout<<"No expenses found. \n";
             return;
         }
         int id;
         while(true){
             cout << "Enter expense ID to update: ";
             if (!(cin >> id)) {
                cout << "Invalid ID. Please try again.\n";
                cin.clear();
                cin.ignore(1000, '\n');
            }

             id--;

             if(id >= 0 && id < expenseSize){
                break;
             }

         }
         double am = readPositiveDouble("Enter the amount: ");
         string date = readValidDate("Enter new date (DD-MM-YYYY): ");
         string category = chooseCategory();

         expenseArr[id].setAmount(am);
         expenseArr[id].setDate(date);
         expenseArr[id].setCategory(category);
         cout<<"Expense of id "<<id+1<<" updated successfully.\n";
         saveExpense();

    }

    void updateBudget(){
        viewBudget();
        if(budgetSize==0){
             cout<<"No budget found. \n";
             return;
         }
         int id;
         while(true){
             cout<<"Enter budget ID to update : ";

             if (!(cin >> id)) {
                    cout << "Invalid ID. Please try again.\n";
                    cin.clear();
                    cin.ignore(1000, '\n');
                  continue;
                }
             id--;
             if(id<0 || id>=budgetSize){
               continue;
             }
              break;
         }
         string category = readNonEmptyString("Enter new category: ");
         for(int i = 0; i < budgetSize; i++){
            if(i != id && budgetArr[i].getCategory() == category){
                cout << "Another budget already uses this category.\n";
                return;
            }
         }

         bool found = false;
         for (int i = 0; i < categoriesSize; i++) {
             if (categories[i] == category) {
                found = true;
                break;
             }
         }

         if (!found) {
            categories[categoriesSize] = category;
            categoriesSize++;
         } else {
            cout << "Category already exists. Using existing one.\n";
         }

         double limit= readPositiveDouble("Enter new limit: ");

         budgetArr[id].setCategory(category);
         budgetArr[id].setLimit(limit);
         cout<<"Budget of id "<<id+1<<" updated successfully.\n";
         saveBudget();

    }

    void deleteIncome(){
        viewIncome();
        if(incomeSize==0){
             cout<<"No Incomes found. \n";
             return;
         }
         int id;
         while(true){
             cout << "Enter income ID to delete: ";
             if (!(cin >> id)) {
                cout << "Invalid ID. Please try again.\n";
                cin.clear();
                cin.ignore(1000, '\n');
            }
             id--;

             if(id >= 0 && id < incomeSize){
                break;
             }

         }
         for(int i=id ; i<incomeSize-1 ; i++){
            incomeArr[i]=incomeArr[i+1];
         }
         incomeSize--;
         cout<<"Income of id "<<id+1<<" deleted successfully.\n";
         saveIncome();

    }

    void deleteExpense(){
        viewExpense();
        if(expenseSize==0){
             cout<<"No expenses found. \n";
             return;
         }
         int id;
         while(true){
             cout << "Enter expense ID to delete: ";
             if (!(cin >> id)) {
                cout << "Invalid ID. Please try again.\n";
                cin.clear();
                cin.ignore(1000, '\n');
            }
             id--;

             if(id >= 0 && id < expenseSize){
                break;
             }

         }
         for(int i=id ; i<expenseSize-1 ; i++){
            expenseArr[i]=expenseArr[i+1];
         }
         expenseSize--;
         saveExpense();
         cout<<"Expense of id "<<id+1<<" deleted successfully.\n";

    }

    void deleteBudget(){
        viewBudget();
        if(budgetSize==0){
             cout<<"No budget found. \n";
             return;
         }
         int id;
         while(true){
             cout << "Enter budget ID to delete: ";
             if (!(cin >> id)) {
                cout << "Invalid ID. Please try again.\n";
                cin.clear();
                cin.ignore(1000, '\n');
            }
             id--;

             if(id >= 0 && id < budgetSize){
                break;
             }

         }
         string deletedCategory = budgetArr[id].getCategory();

         for(int i=id ; i<budgetSize-1 ; i++){
            budgetArr[i]=budgetArr[i+1];
         }
         budgetSize--;

         for(int i = 0; i < categoriesSize; i++){
            if(categories[i] == deletedCategory){
                for(int j = i; j < categoriesSize - 1; j++){
                    categories[j] = categories[j + 1];
                }
                categoriesSize--;
                break;
            }
        }

         cout<<"Budget of id "<<id+1<<" deleted successfully.\n";
         saveBudget();

    }
    void showReport(){
        cout<<"-----------------Report-------------------------\n";
        double totalIncome = viewIncome();
        double totalExpense = viewExpense();
        double net = totalIncome - totalExpense;

        cout << "-----------------------------------------------\n";

        if(net >= 0){
            cout << "Net Balance : " << net << "\n";
            cout << "Debt        : 0\n";
        } else {
            cout << "Net Balance : 0\n";
            cout << "Debt        : " << -net << "\n";
        }

        cout << "-----------------------------------------------\n";
    }

    void saveIncome(){
        ofstream file("income.txt");
        file<<incomeSize<<"\n";
        for(int i=0 ; i<incomeSize ;i++){
            file<<incomeArr[i].getAmount()<<" "
            <<incomeArr[i].getDate()<<" "
            <<incomeArr[i].getSource()<<"\n";
        }
        file.close();
    }
    void saveExpense(){
        ofstream file("expense.txt");
        file<<expenseSize<<"\n";
        for(int i=0 ; i<expenseSize ;i++){
            file<<expenseArr[i].getAmount()<<" "
            <<expenseArr[i].getDate()<<" "
            <<expenseArr[i].getCategory()<<"\n";
        }
        file.close();
    }
    void saveBudget(){
        ofstream file("budget.txt");
        file<<budgetSize<<"\n";
        for(int i=0 ; i<budgetSize ;i++){
            file<<budgetArr[i].getLimit()<<" "
            <<budgetArr[i].getCategory()<<"\n";
        }
        file.close();
    }
    string trim(const string &str){
        int start=0,end=str.length()-1;
        while(start<=end&&str[start]==' '){
                    start++;
            }
        while(end>=start&&str[end]==' '){
                    end--;
            }
            return str.substr(start,end-start+1);
    }

    void loadIncome(){
        ifstream file("income.txt");
        if(!file){
            return;
        }
        string line;
        getline(file,line);
        int num =stoi(line);
        incomeSize=num;
        incomeCapacity=incomeSize+5;
        delete[] incomeArr;
        incomeArr = new Income[incomeCapacity];

        for(int i=0 ; i<incomeSize ; i++){
            if(!getline(file,line)){
                break;
            }
            stringstream ss(line);
            double am;
            string d,s;

            ss>>am;
            ss>>d;
            getline(ss,s);
            s=trim(s);

            incomeArr[i]=Income(am,d,s);
        }
        file.close();
    }

    void loadExpense(){
        ifstream file("expense.txt");
        if(!file){
            return;
        }
        string line;
        getline(file,line);
        int num =stoi(line);
        expenseSize=num;
        expenseCapacity=expenseSize+5;
        delete[] expenseArr;
        expenseArr = new Expense[expenseCapacity];

        for(int i=0 ; i<expenseSize ; i++){
            if(!getline(file,line)){
                break;
            }
            stringstream ss(line);
            double am;
            string d,c;

            ss>>am;
            ss>>d;
            getline(ss,c);
            c=trim(c);

            expenseArr[i]=Expense(am,d,c);
        }
        file.close();
    }

    void loadBudget(){
        ifstream file("budget.txt");
        if(!file){
            return;
        }
        string line;
        getline(file,line);
        int num =stoi(line);
        budgetSize=num;
        budgetCapacity=budgetSize+5;
        delete[] budgetArr;
        budgetArr = new Budget[budgetCapacity];

        for(int i=0 ; i<budgetSize ; i++){
            if(!getline(file,line)){
                break;
            }
            stringstream ss(line);
            double l;
            string c;
            ss>>l;
            getline(ss,c);
            c=trim(c);

            budgetArr[i]=Budget(c,l);
        }
        categoriesSize = 0;
        for(int i = 0; i < budgetSize; i++){
            categories[categoriesSize++] = budgetArr[i].getCategory();
        }
        file.close();
    }
};
int main()
{
    Maneger m;
    m.loadIncome();
    m.loadExpense();
    m.loadBudget();
    int choice;

    do{
        cout<<"---------------------Menu----------------------\n"
            <<"1.Add Income.   |  "<<"2.View Income.   |  "<<"3.Update Income.   |  "<<"4.Delete Income.\n"
            <<"5.Add Expense.  |  "<<"6.View Expense.  |  "<<"7.Update Expense.  |  "<<"8.Delete Expense.\n"
            <<"9.set Budget.   |  "<<"10.View Budget.  |  "<<"11.update Budget.  |  "<<"12.delete Budget.\n"
            <<"13.Show Report. |  "<<"14.Exit.\n";
        cout<<"-----------------------------------------------\n";
        cout<<"Enter Your Choice : "<<"\n";
        if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(1000, '\n');
            }
        switch(choice){
            case 1:
                m.addIncome();
                break;
            case 2:
                m.viewIncome();
                break;
            case 3:
                m.updateIncome();
                break;
            case 4:
                m.deleteIncome();
                break;
            case 5:
                m.addExpense();
                break;
            case 6:
                m.viewExpense();
                break;
            case 7:
                m.updateExpense();
                break;
            case 8:
                m.deleteExpense();
                break;
            case 9:
                m.setBudget();
                break;
            case 10:
                m.viewBudget();
                break;
            case 11:
                m.updateBudget();
                break;
            case 12:
                m.deleteBudget();
                break;
            case 13:
                m.showReport();
                break;
            case 14:
                cout<<"Exiting.."<<"\n";
                m.saveIncome();
                m.saveExpense();
                m.saveBudget();
                break;
            default:
                cout<<"invalid choice"<<"\n";
        }
    }while(choice!=14);

    return 0;
}
