#include "employee.h"


int delete_employee(struct json_object *employees)
{
	int id, i, count = 0;
    char ch;

	struct json_object *employee;
	struct json_object *emp_id;

    while(1)
    {
	    printf("enter the employee ID to delete: ");
	    if(scanf("%d", &id) != 1)
        {
            printf("\nEnter numbers only.\n");
            while(getchar() != '\n');
            continue;
        }
        getchar();

        if(!validate_id(id))
        {
            printf("Invalid ID! Enter a positive numbers only!\n");
            continue;
        }
        if(!validate_duplicate_id(employees,id))
        {
            printf("Employee ID found!\n");
            break;
        }
        printf("Employee ID not found!\n");
    }

	for(i=0; i< json_object_array_length(employees); i++)
	{
		employee = json_object_array_get_idx(employees, i);

		if(json_object_object_get_ex(employee, "employee_ID",&emp_id))
		{
			if(json_object_get_int(emp_id)==id)
			{
                printf("Employee ID: %d\n", id);
                printf("Do you want to delete this employee? Y/N\n");

                printf("\nEnter your choice Y/N : ");
                scanf("%c",&ch);
                
                if(ch == 'y' || ch == 'Y')
                {
                    json_object_array_del_idx(employees, i, 1);
                    printf("\nEmployee Data deleted successfilly.\n");
                    return 1;
                }
                else
                {
                    printf("deletion cancelled.\n");
                    return 0;
                }
			}
		}
	}
	return 0;
}


