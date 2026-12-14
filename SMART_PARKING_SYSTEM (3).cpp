#include<iostream>
#include<string>
using namespace std;
const int MAX_SLOTS = 5;     
const int MAX_QUEUE = 10;    
const int MAX_STACK = 50;    
const int RATE_PER_HOUR = 50; 
int getInt(string message,int low,int high)
{
    int value;
    while(1)
    {
        cout<<message;
        if(cin>>value && value>=low && value<=high)
        {
            return value;
        }
        cin.clear();
        cin.ignore(1000,'\n');
        cout<<" Invalid input! Enter a number from"<<low<<"to"<<high<<".\n";
    }
}
//Array - Parking Slots
struct Slot
{
    int occupied;
    string regNo;
};
Slot slots[MAX_SLOTS];   
void initSlots()
{
    for(int i=0;i<MAX_SLOTS;i++)
    {
        slots[i].occupied=0;
        slots[i].regNo=" ";
    }
}
int findFreeSlot()
{
    for(int i=0;i< MAX_SLOTS;i++)
    {
        if (!slots[i].occupied)
        {		
            return i;
        }
    }
    return -1;
}
void displaySlots()
{
    cout<<"\n------ PARKING SLOTS ------\n";
    for(int i=0;i<MAX_SLOTS;i++)
    {
        cout<<"Slot"<<i+1<<":";
        if(slots[i].occupied)
        {
            cout<<"OCCUPIED("<<slots[i].regNo<<")\n";
        }
        else
        {
            cout<<"AVAILABLE\n";
        }
    }
}
//Queue - Waiting List (FIFO, circular array)
struct Vehicle
{
    string regNo;
    string owner;
};
class WaitingQueue
{
private:
    Vehicle items[MAX_QUEUE];
    int front;
    int rear;
    int count;
public:
    WaitingQueue()
    {
        front=0;
        rear=-1;
        count=0;
    }
    int isEmpty() 
	{ 
	  return count==0; 
	}
    int isFull() 
	{ 
	 return count==MAX_QUEUE; 
	}
    void enqueue(Vehicle v)
    {
    	if(isFull())
    	{
    		cout<<"Waiting queue is full!\n";
    		return;
		}
        rear=(rear+1)%MAX_QUEUE;
        items[rear]=v;
        count++;
        cout<<"[QUEUE] Enqueue ->"<<v.regNo<<" added to waiting list.\n";
    }
    void enqueueFront(Vehicle v)
    {
    	if(isFull())
    	{
    		cout<<"Queue is full!\n";
    		return;
		}
		front=(front-1+MAX_QUEUE)%MAX_QUEUE;
		items[front]=v;
		count++;
		cout<<"[QUEUE] Vehicle"<<v.regNo<<"restored at front of waiting list. \n";
	}
    Vehicle dequeue()
    {
    	if(isEmpty())
    	{
    		cout<<"Waiting queue is empty!\n";
    		return Vehicle();
		}
        Vehicle v=items[front];
        front=(front+1)%MAX_QUEUE;
        count--;
        cout<<"[QUEUE] Dequeue ->"<<v.regNo<<" removed from waiting list.\n";
        return v;
    }
    string backRegNo()
    {
        if(isEmpty()) 
		{
		return "";
	    }
        return items[rear].regNo;
    }
    void removeBack()
    {
        if(isEmpty())
		{
		  return;
	    }
        cout<<"[QUEUE] Removed"<<items[rear].regNo<<"from the back of the waiting list.\n";
        rear=(rear-1+MAX_QUEUE)%MAX_QUEUE;
        count--;
    }
    int contains(string regNo)
    {
        for(int i=0;i<count;i++)
        {
            int index=(front+i)%MAX_QUEUE;
            if (items[index].regNo==regNo)
            {
                return 1;
            }
        }
        return 0;
    }
    void display()
    {
        cout<<"\n------ WAITING QUEUE (front -> back) ------\n";
        if(isEmpty())
        {
            cout<<"No vehicles are waiting.\n";
            return;
        }
        for(int i=0;i<count;i++)
        {
            int index=(front+i)%MAX_QUEUE;
            cout<<i+1<<"."<<items[index].regNo<<"(Owner:"<<items[index].owner<<")\n";
        }
    }
};
//Linked list - Vehicle Records & Parking History
struct Record
{
    int recordID;
	string regNo;
    string owner;
    int slotNo;
    int entryHour;
    int exitHour;
    int duration;
    int fee;
    int exited;    
};
struct Node
{
    Record data;
    Node *next;
};
class RecordList
{
private:
    Node *head;
public:
    RecordList() 
	{ 
	  head=NULL; 
	}
	int isEmpty()
	{
		return head==NULL;
	}
    void insertRecord(Record r)
    {
        static int nextRecordID=1;
        r.recordID=nextRecordID++;
		Node *newNode=new Node;
        newNode->data=r;
        newNode->next=NULL;
        if(head==NULL)
        {
            head=newNode;
        }
        else
        {
            Node *temp=head;
            while(temp->next!=NULL)
            {
                temp=temp->next;
            }
            temp->next=newNode;
        }
        cout<<"[LIST] Record of"<<r.regNo<<" inserted in linked list.\n";
    }
    //Linear search 
    Node *searchParked(string regNo)
    {
        Node *temp=head;
        while(temp!=NULL)
        {
            if(temp->data.regNo==regNo && !temp->data.exited)
            {
                return temp;
            }
            temp=temp->next;
        }
        return NULL;
    }
    Node *searchLatest(string regNo)
    {
        Node *temp=head;
        Node *found=NULL;
        while(temp!=NULL)
        {
            if(temp->data.regNo==regNo)
            {
            	if(found==NULL || temp->data.recordID>found->data.recordID)
            	{
                found=temp;
                }
            }
            temp=temp->next;
        }
        return found;
    }
    void deleteParked(string regNo)
    {
        Node *temp=head;
        Node *prev=NULL;
        while(temp!=NULL)
        {
            if(temp->data.regNo==regNo && !temp->data.exited)
            {
                if(prev==NULL)
                {
                    head=temp->next;
                }
                else
                {
                    prev->next=temp->next;
                }
                delete temp;
                cout<<"[LIST] Record of"<<regNo<<"deleted from linked list.\n";
                return;
            }
            prev=temp;
            temp=temp->next;
        }
    }
    //Bubble sort
    void bubbleSort(int choice)
    {
        int n = 0;
        for(Node *t=head;t!=NULL;t=t->next)
        {
            n++;
        }
        if(n<2)
        {
            cout<<"Not enough records to sort.\n";
            return;
        }
        for(int i=0;i<n-1;i++)
        {
            Node *current=head;
            for(int j=0;j<n-i-1;j++)
            {
                Node *nextNode=current->next;
                int needSwap=0;
                if(choice==1 && current->data.duration>nextNode->data.duration)
                {
                    needSwap=1;
                }
                if(choice==2 && current->data.regNo>nextNode->data.regNo)
                {
                    needSwap=1;
                }
                if(needSwap)
                {
                    Record temp=current->data;
                    current->data=nextNode->data;
                    nextNode->data=temp;
                    cout<<"[SORT] Swapped"<<current->data.regNo<<"and"<<nextNode->data.regNo<<"\n";
                }
                current=nextNode;
            }
        }
        cout<<"Records sorted successfully.\n";
    }
    void printRecord(Record r)
    {
        cout<<r.regNo<<"| Owner:"<<r.owner<<"| Slot:"<<r.slotNo<<"| Entry:"<<r.entryHour<<":00";
        if(r.exited)
        {
            cout<<"| Exit:"<<r.exitHour<<":00 | Duration:"<<r.duration<<"hr | Fee: Rs"<<r.fee<<"\n";
        }
        else
        {
            cout<<"| Status: PARKED\n";
        }
    }
    void displayAll()
    {
        cout<<"\n------ ALL VEHICLE RECORDS ------\n";
        if(head==NULL)
        {
            cout<<"No records yet.\n";
            return;
        }
        int no=1;
        for(Node *t=head;t!=NULL;t=t->next)
        {
            cout<<no++<<".";
            printRecord(t->data);
        }
    }
    void displayHistory()
    {
        cout<<"\n------ PARKING HISTORY ------\n";
        int any=0;
        int no=1;
        for(Node *t=head;t!=NULL;t=t->next)
        {
            if(t->data.exited)
            {
                cout<<no++<<".";
                printRecord(t->data);
                any=1;
            }
        }
        if(!any)
        {
            cout<<"No completed parking transactions yet.\n";
        }
    }
    ~RecordList()
    {
    	Node *temp=head;
    	while(temp!=NULL)
    	{
    		Node *nextNode=temp->next;
    		delete temp;
    		temp=nextNode;
		}
		head=NULL;
	}
};

//Stack - Undo Operations (LIFO)
const int ACT_PARK=1;
const int ACT_WAIT=2;  
const int ACT_EXIT=3; 
struct Action
{
    int type;
    string regNo;
    int slotNo;
    int hadWaitingVehicle;
    string nextRegNo;
    string nextOwner;
};
class UndoStack
{
private:
    Action items[MAX_STACK];
    int top;
public:
    UndoStack() 
	{ 
	  top=-1; 
	}
    int isEmpty() 
	{ 
	  return top==-1; 
	}
	Action peek()
	{
		return items[top];
	}
    void push(Action a)
    {
        if(top==MAX_STACK-1)
        {
            for(int i=0;i<MAX_STACK-1;i++)
            {
               items[i]=items[i+1];
            }
            top--;
        }
        top++;
        items[top]=a;
        cout<<"[STACK] Push -> action saved for undo("<<a.regNo<<").\n";
    }
    Action pop()
    {
    	if(isEmpty())
    	{
    		cout<<"Stack is empty!\n";
    		return Action();
		}
        Action a= items[top];
        top--;
        cout<<"[STACK] Pop -> last action taken out for undo("<<a.regNo<<").\n";
        return a;
    }
    void display()
    {
        cout<<"\n------ UNDO STACK (top -> bottom) ------\n";
        if(isEmpty())
        {
            cout<<"Stack is empty.\n";
            return;
        }
        for(int i=top;i>=0;i--)
        {
            cout<<"  ";
            if(items[i].type==ACT_PARK)
			{
			  cout<<"PARK";
		    }
            if(items[i].type==ACT_WAIT) 
			{
			  cout<<"WAIT";
			}
            if(items[i].type==ACT_EXIT) 
			{
			  cout<<"EXIT";
		    }
            cout<<items[i].regNo<<"\n";
        }
    }
};
// Global objects used by the whole program
WaitingQueue waitQueue;
RecordList records;
UndoStack undoStack;

//Main operations
//Vehicle Registration & Slot Allocation 
void parkVehicle()
{
    Vehicle v;
    cout<<"\nEnter registration number (no spaces):";
    cin>>v.regNo;
    if(records.searchParked(v.regNo)!=NULL || waitQueue.contains(v.regNo))
    {
        cout<<"This vehicle is already parked or waiting!\n";
        return;
    }
    cout<<"Enter owner name: ";
    cin.ignore(1000,'\n');
    getline(cin,v.owner);
    int slotIndex=findFreeSlot();
    if(slotIndex!=-1)
    {
        int hour=getInt("Enter entry time (hour, 0-23):",0,23);
        slots[slotIndex].occupied=1;
        slots[slotIndex].regNo=v.regNo;
        Record r;
        r.regNo=v.regNo;
        r.owner=v.owner;
        r.slotNo=slotIndex+1;
        r.entryHour=hour;
        r.exitHour=0;
        r.duration=0;
        r.fee=0;
        r.exited=0;
        cout<<"\nVehicle"<<v.regNo<<"entered and parked in slot"<<slotIndex+1<<".\n";
        records.insertRecord(r);
        Action a;
        a.type=ACT_PARK;
        a.regNo=v.regNo;
        a.slotNo=slotIndex+1;
        undoStack.push(a);
    }
    else
    {
        if(waitQueue.isFull())
        {
            cout<<"Parking lot and waiting list are both full!\n";
            return;
        }
        cout<<"\nParking is full! Vehicle"<<v.regNo<<"must wait.\n";
        waitQueue.enqueue(v);
        Action a;
        a.type=ACT_WAIT;
        a.regNo=v.regNo;
        a.slotNo=0;
        undoStack.push(a);
    }
}

//Vehicle Exit, Fee Calculation & Assign slot to next waiting vehicle
void exitVehicle()
{
    string regNo;
    cout<<"\nEnter registration number of exiting vehicle: ";
    cin>>regNo;
    Node *node=records.searchParked(regNo);   
    if(node==NULL)
    {
        cout<<"No parked vehicle found with this registration number.\n";
        return;
    }
    int exitHour=getInt("Enter exit time (hour, 0-23):",0,23);
    int duration=exitHour-node->data.entryHour;
    if(duration<0)
    {
        duration=duration+24;
	}      
    if(duration==0)
    {
        duration=1;
    }
    int fee=duration*RATE_PER_HOUR;
    node->data.exitHour=exitHour;
    node->data.duration=duration;
    node->data.fee=fee;
    node->data.exited=1;
    
    int slotNo=node->data.slotNo;
    slots[slotNo-1].occupied=0;
    slots[slotNo-1].regNo="";
    cout<<"\nVehicle"<<regNo<<"exited from slot"<<slotNo<<".\n";
    cout<<"Parking duration:"<<duration<<"hour(s)\n";
    cout<<"Parking fee: Rs"<<fee<<"(Rs"<<RATE_PER_HOUR<<"per hour)\n";

    Action a;
    a.type=ACT_EXIT;
    a.regNo=regNo;
    a.slotNo=slotNo;
    a.hadWaitingVehicle=0;
    a.nextRegNo="";
    a.nextOwner="";
    if(!waitQueue.isEmpty())
    {
        Vehicle next=waitQueue.dequeue();
        a.hadWaitingVehicle=1;
        a.nextRegNo=next.regNo;
        a.nextOwner=next.owner;
        slots[slotNo-1].occupied=1;
        slots[slotNo-1].regNo=next.regNo;
        Record r;
        r.regNo=next.regNo;
        r.owner=next.owner;
        r.slotNo=slotNo;
        r.entryHour=exitHour;     
        r.exitHour=0;
        r.duration=0;
        r.fee=0;
        r.exited=0;
        cout<<"Waiting vehicle"<<next.regNo<<"is now parked in slot"<<slotNo<<".\n";
        records.insertRecord(r);
    }
    undoStack.push(a);
}
//Search Vehicle (Linear Search)
void searchVehicle()
{
    string regNo;
    cout<<"\nEnter registration number to search:";
    cin>>regNo;
    Node *node=records.searchLatest(regNo);
    if(node!=NULL)
    {
        cout<<"Vehicle found:\n";
        records.printRecord(node->data);
    }
    else if(waitQueue.contains(regNo))
    {
        cout<<"Vehicle"<<regNo<<"is in the waiting queue.\n";
    }
    else
    {
        cout<<"Vehicle not found.\n";
    }
}
void undoOperation()
{
    if(undoStack.isEmpty())
    {
        cout<<"\nNothing to undo.\n";
        return;
    }
    Action a=undoStack.peek();
    if(a.type==ACT_PARK)
    {
        Node *node=records.searchParked(a.regNo);
        if(node==NULL)
        {
            cout<<"Cannot undo! Vehicle is no longer parked.\n";
            return;
        }
        slots[a.slotNo-1].occupied=0;
        slots[a.slotNo-1].regNo="";
        records.deleteParked(a.regNo);
        undoStack.pop();
        cout<<"Undo done! Parking of"<<a.regNo<<" reversed (Slot"<<a.slotNo<<" is free).\n";
    }
    else if(a.type==ACT_WAIT)
    {
        if(waitQueue.backRegNo()==a.regNo)
        {
            waitQueue.removeBack();
            undoStack.pop();
            cout<<"Undo done!"<<a.regNo<<"removed from the waiting list.\n";
        }
        else
        {
            cout<<"Cannot undo! Vehicle is no longer waiting.\n";
        }
    }
    else if(a.type==ACT_EXIT)
    {
    	Node *node=records.searchLatest(a.regNo);
    	if(node==NULL || !node->data.exited)
    	{
    		cout<<"Cannot undo! Record not found! \n";
    		return;
		}
		if(a.hadWaitingVehicle==1)
		{
			Node *nextNode=records.searchParked(a.nextRegNo);
			if(nextNode==NULL)
			{
				cout<<"Cannot undo! Waiting vehicle record not found!\n";
				return;
			}
			Vehicle v;
			v.regNo=a.nextRegNo;
			v.owner=a.nextOwner;
			records.deleteParked(a.nextRegNo);
			waitQueue.enqueueFront(v);
		}
		node->data.exited=0;
		node->data.exitHour=0;
		node->data.duration=0;
		node->data.fee=0;
		slots[a.slotNo-1].occupied=1;
		slots[a.slotNo-1].regNo=a.regNo;
		undoStack.pop();
		cout<<"Undo done! Exit of"<<a.regNo<<"reversed. Vehicle restored to slot"<<a.slotNo<<".\n";
    }
}

//Sort records
void sortRecords()
{
    cout<<"\n1. Sort by parking duration\n";
    cout<<"2. Sort by registration number\n";
    int choice=getInt("Enter choice:",1,2);
    records.bubbleSort(choice);
    records.displayAll();
}

//Sample data 
void addHistory(string regNo,string owner,int slotNo,int entry,int exitTime)
{
    Record r;
    r.regNo=regNo;
    r.owner=owner;
    r.slotNo=slotNo;
    r.entryHour=entry;
    r.exitHour=exitTime;
    r.duration=exitTime-entry;
    if(r.duration<0)
    {
    	r.duration=r.duration+24;
	}
	if(r.duration==0)
	{
		r.duration=1;
	}
    r.fee=r.duration*RATE_PER_HOUR;
    r.exited=1;
    records.insertRecord(r);
}
void addParked(string regNo,string owner,int slotNo,int entry)
{
    Record r;
    r.regNo=regNo;
    r.owner=owner;
    r.slotNo=slotNo;
    r.entryHour=entry;
    r.exitHour=0;
    r.duration=0;
    r.fee=0;
    r.exited=0;

    slots[slotNo-1].occupied=1;
    slots[slotNo-1].regNo=regNo;
    records.insertRecord(r);
}
void addWaiting(string regNo,string owner)
{
    Vehicle v;
    v.regNo=regNo;
    v.owner=owner;
    waitQueue.enqueue(v);
}
void loadSampleData()
{
    if(!records.isEmpty() || !waitQueue.isEmpty())
    {
    	cout<<"\nCannot load data!"<<"System already contains records or waiting vehicles.\n";
    	return;
	}
	for(int i=0;i<MAX_SLOTS;i++)
	{
		if(slots[i].occupied)
		{
			cout<<"Parking slots are not empty!\n";
			return;
		}
	}
    cout<<"\nLoading data...\n";

    //vehicles that already left
    addHistory("LEA-1234","Ahmed",1,8,10);
    addHistory("ABC-567","Sara",2,9,13);
    addHistory("LRX-890","Bilal",3,7,8);

    //parking lot is full (all 5 slots taken)
    addParked("LEB-111","Usman",1,9);
    addParked("KHI-222","Ayesha",2,10);
    addParked("ISB-333","Hamza",3,8);
    addParked("PEW-444","Zainab",4,11);
    addParked("RWP-555","Umer",5,12);
    
    //two vehicles are waiting
    addWaiting("MUL-666","Fatima");
    addWaiting("QTA-777","Hassan");
    cout<<"Data loaded: 3 history records, 5 parked vehicles, 2 waiting.\n";
}
// Menu
void showMenu()
{
    cout<<"\n==========================================\n";
    cout<<"SMART PARKING LOT MANAGEMENT SYSTEM\n";
    cout<<"==========================================\n";
    cout<<"1. Park a vehicle (register / allocate slot)\n";
    cout<<"2. Vehicle exit (calculate fee)\n";
    cout<<"3. Display parking slots\n";
    cout<<"4. Display waiting queue\n";
    cout<<"5. Display all vehicle records\n";
    cout<<"6. Display parking history\n";
    cout<<"7. Search vehicle\n";
    cout<<"8. Undo last operation\n";
    cout<<"9. Display undo stack\n";
    cout<<"10. Sort parking records\n";
    cout<<"11. Load sample data\n";
    cout<<"0. Exit program\n";
    cout<<"==========================================\n";
}
int main()
{
    initSlots();
    cout<<"Load data to try the system? (1 = Yes, 0 = No)\n";
    if(getInt("Enter choice:",0,1) == 1)
    {
	
        loadSampleData();
    }
    int choice;
    do
    {
        showMenu();
        choice=getInt("Enter your choice:",0,11);
        switch(choice)
        {
        case 1:  
		parkVehicle();            
		break;
        case 2:  
		exitVehicle();            
		break;
        case 3:  
		displaySlots();           
		break;
        case 4:  
		waitQueue.display();      
		break;
        case 5:  
		records.displayAll();     
		break;
        case 6:  
		records.displayHistory();
		break;
        case 7: 
		searchVehicle();          
		break;
        case 8:  
		undoOperation();          
		break;
        case 9:  
		undoStack.display();      
		break;
        case 10: 
		sortRecords();            
		break;
        case 11: 
		loadSampleData();         
		break;
        case 0:  
		cout<<"\nThank you for using the system. Goodbye!\n"; 
		break;
        }
    } 
	while(choice!=0);
    return 0;
}
