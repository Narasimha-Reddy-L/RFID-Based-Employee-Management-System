#include "employee.h"
#include "rfid.h"

int read_rfid();

int read_rfid()
{

	int rfid;
	rfid = rfid_main();
	printf("%d",rfid);
	printf("Received RFID %d\n",rfid);
	return rfid;
}


pthread_t tid;
struct json_object *root = NULL;

int display_menu()
{
    int ch;

    printf("\nEmployee Data Management System\n");


    printf("\nOption 1: Query Employee Data\n");
    printf("Option 2: Update Employee Data\n");
    printf("Option 3: Add Employee Data\n");
    printf("Option 4: Delete Employee Data\n");
    printf("Option 5: Exit\n");

    printf("\nEnter the Option Number:");
    scanf("%d",&ch);

    return ch;
}

int main()
{
    //struct json_object *root=NULL;
    struct json_object *employees;


    root = parse_json_file("employee.json");

    if (root == NULL)
    {
        return 1;
    }

    employees = json_object_object_get(root, "employees");

    int ch;
    printf("\nEmployee Data Processing using JSON input format\n");

    while(1)
    {
        ch = display_menu();

        switch(ch)
        {
            case 1:
                pthread_create(&tid, NULL, query_thread, employees);
                pthread_join(tid, NULL);
                break;

            case 2:
                pthread_create(&tid, NULL, update_thread, employees);
                pthread_join(tid, NULL);
                break;

            case 3:
                pthread_create(&tid, NULL, add_thread, employees);
                pthread_join(tid, NULL);
                break;

            case 4:
                pthread_create(&tid, NULL, delete_thread, employees);
                pthread_join(tid, NULL);
                break;

            case 5:
                printf("\nExiting Employee Management System...\n");
                json_object_put(root);
                return 0;

            default:
                printf("\nInvalid Option! Choose correct option!\n");
        }
    }
    return 0;
}
