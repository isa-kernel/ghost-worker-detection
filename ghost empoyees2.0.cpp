#include <iostream>
#include <string>
using namespace std;

/* GHOST WORKER DETECTION SYSTEM Detects ghost workers in Army and Police payroll Applies pension cut and labels ACTIVE, FLAG, INSPECT */

// Base class
class INPUT{
protected:
    string name, id, hierarchy,asseser;
    double salary;

public:
	//constructor
    INPUT(){
    	cout<<"**use CAPITAL throughout!**\n\n";
        cout << "\nEnter your name:";
        cin>>asseser;
    }
    
    void input(){
        cout << "\nEnter Name: ";
        cin >> name;
        cout << "Enter ID No: ";
        cin >> id;
    }

    virtual void show() = 0; // pure virtual function (polymorphism)
	//destructor
    ~INPUT(){
        cout << "\nExited process Successfully\n";
    }
};


// ARMY CLASS
class ARMY : public virtual INPUT
{
public:
	//armyRank() gets the rank of candidte and determines level of pay from the rank inputted
    void armyRank(){
        cout << "\n--- ARMY RANKS ---\n";
        cout << "CADET\nPRIVATE\nCORPORAL\nSERGEANT\nOFFICER\nMAJOR\n";

        cout << "Enter Rank: ";
        cin >> hierarchy;
	//exception handling try catch and throw
        try {
            if (hierarchy == "CADET")
                salary = 7000;
            else if (hierarchy == "PRIVATE"){
            	salary = 30000;
			}else if (hierarchy == "CORPORAL"){
				 salary = 47000;
			}else if (hierarchy == "SERGEANT"){
				salary = 60000;
			}else if (hierarchy == "OFFICER"){
				salary = 85000;
			}else if (hierarchy == "MAJOR"){
				salary = 95000;
			}else{
			throw hierarchy;	
			}
                
        }
        catch (string r){
            cout << "Invalid Rank Entered!:"<<r<<"\n";
            salary = 0;
        }

        cout << "Salary: " << salary << endl;
    }
	//show() has runs input() from base class to get name & id then in army class get armyRank()
    void show()   {
        cout << "\n*** ARMY CANDIDATE ***\n";
        input();
        armyRank();
    }
};


// POLICE CLASS
class POLICE : public virtual INPUT{
public:
	//policeRank() gets the rank of candidte and determines level of pay fromthe rank inputted
    void policeRank(){
        cout << "\n--- POLICE RANKS ---\n";
        cout << "CONSTABLE\nCORPORAL\nSERGEANT\nCHIEF\nINSPECTOR\n";

        cout << "Enter Rank: ";
        cin >> hierarchy;
		//exception handling try catch and throw
        try{
            if (hierarchy == "CONSTABLE"){
            	salary = 30000;
			}else if (hierarchy == "CORPORAL"){
				 salary = 40000;
			}else if (hierarchy == "SERGEANT"){
				salary = 50000;
			}else if (hierarchy == "CHIEF"){
				 salary = 65000;
			}else if (hierarchy == "INSPECTOR"){
				salary = 80000;
			}else{
				throw hierarchy;
			}   
        }
        catch (string r){
            cout << "Invalid Rank!:"<<r<<"\n";
            salary = 0;
        }

        cout << "Salary: " << salary << endl;
    }
//show() has runs input() from base class to get name & id then in police class get policeRank()
    void show(){
        cout << "\n*** POLICE CANDIDATE ***\n";
        input();
        policeRank();
    }
};

// BUDGET CLASS TO CHECK IF CANDIDATE'S STATUS IS ACTIVE OR NOT THEN DETERMINE IF PAYMENT IS GOING TO BE RELEASED BASED ON THAT ANALYSIS AND ALSO CALCULATE PENSION CUT AND NET PAY
class BUDGET : public ARMY, public POLICE{
private:
    double pensionCut, pay;
    string status, interview, practice;

public:

    // final overrider
    void show(){
        // handled by ARMY::show() or POLICE::show() in main
    }

    void checkStatus(){
        cout << "\nHas candidate attended HR interview (YES/NO): ";
        cin >> interview;
        cout << "Has candidate attended practice runs (YES/NO): ";
        cin >> practice;

        if (interview == "YES" && practice == "YES"){
        	 status = "ACTIVE";
		}else if (interview == "NO" && practice == "NO"){
        	status = "FLAG";
		}else{
        	status = "INSPECT";
		}
        
        cout << "Status: " << status << endl;
    }

    void checkStatus(string dept)//COMPILE TIME POLYMOPHISM USING TYPE OF PARAMETER
    {
        cout << "\nDepartment: " << dept<<"  Rank:"<<hierarchy<< endl;
        checkStatus();
    }
	//PAY IS ONLY FOR THOSE CLEARED ACTIVE.THOUGH ALL WILL RECIEVE A PENSION CUT TILL OFFICIAL INFO HAS BEEN COMMUNICATED THAT IT'S CLEAR THEIR INDEED GHOST WORKERS.
    void budgetAnalysis(){
        pensionCut = 0.07 * salary;
        pay = (status == "ACTIVE") ? salary - pensionCut : 0;//question mark/colon operater to check if ACTIVE calc if not pay is 0
    }


    void display(){
        cout << "\n--- FINAL REPORT ---\n";
        cout << "Candidate ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Status: " << status << endl;
        cout << "Gross Salary: " << salary << endl;
        cout << "Pension Cut: " << pensionCut << endl;
        cout << "Net Pay: " << pay << endl;
    }
};



 main()
{
    BUDGET data;
    BUDGET *obj = &data; //obj pointer linked with data object hence displays info of data

    int choice, roster;

    cout << "\n==== GHOST WORKER DETECTION SYSTEM ====\n\n";

    while (true){
        cout << "1. Army Assessment\n"<<"2. Police Assessment\n"<<"3. Exit\n"<<"Enter Choice: ";
        cin >> choice;

        switch (choice){
        	//Runs when army is choosen
        case 1:
            cout << "Enter Number of Army Candidates you want to asses: ";
            cin >> roster;
			//loops to determine number of candidates that you  want to asses
            for (int i = 0; i < roster; i++){
                obj->ARMY::show();
                obj->checkStatus("ARMY");
                obj->budgetAnalysis();
                obj->display();
            }
            break;
		//Runs when police is choosen
        case 2:
            cout << "Enter Number of Police Candidates you want to asses: ";
            cin >> roster;

            for (int i = 0; i < roster; i++){
                obj->POLICE::show();//scope resolution operater to kill ambiguity
                obj->checkStatus("POLICE");
                obj->budgetAnalysis();
                obj->display();
            }
            break;
		
        case 3:
            cout << "Exiting System...\n";
            break;

        default:
            cout << "Invalid Choice!\n";
            continue;
        }

        if (choice == 3)
            break;
    }

    
}
