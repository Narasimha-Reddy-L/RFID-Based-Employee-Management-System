#include "employee.h"
#include <ctype.h>

int validate_id(int id)
{
    if(id >= 0)
        return 1;

    return 0;
}

int validate_duplicate_id(struct json_object *employees, int id)
{
    int i, count;

    count = json_object_array_length(employees);

    for(i=0; i< count; i++)
    {
        struct json_object *employee;
        struct json_object *id_obj;

        employee = json_object_array_get_idx(employees,i);

        json_object_object_get_ex(employee,"employee_ID",&id_obj);

        if(json_object_get_int(id_obj) == id)
            return 0;
    }
    return 1;
}

int validate_name(const char *name)
{
    int i;
    if(name == NULL || name[0] == '\0')
        return 0;
    
    for(i=0; name[i] != '\0'; i++)
    {
        if(!isalpha((unsigned char)name[i]) && name[i] != ' ')
            return 0;
    }
     return 1;
}

int validate_age(int age)
{
    if(age >=18 && age <=100)
        return 1;
    return 0;
}

int validate_mobile(const char *mobile)
{
    int i, count=0;

    if(mobile == NULL || mobile[0] == '\0')
        return 0;

    for(i=0; mobile[i] != '\0'; i++)
    {
        if(mobile[i] >= '0' && mobile[i] <= '9')
            count++;
        else
            return 0;
    }

    if(count == 10)
        return 1;
    return 0;
}

