#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<json-c/json.h>
#include <pthread.h>
int read_rfid();

int read_rfid();

extern struct json_object *root;

int display_menu(); //display function

struct json_object *parse_json_file(const char*filename); // 

//query the employee details
int get_employee_data(struct json_object *employees);

//add employee details
int add_employee(struct json_object *employees);

//delete employee details
int delete_employee (struct json_object *employees);

//modify employee details
int modify_employee_data(struct json_object *employees);

//validate inputs
int validate_id(int id);
int validate_duplicate_id(struct json_object *employees, int id);
int validate_name(const char *name);
int validate_age(int age);
int validate_mobile(const char *mobile);

void *query_thread(void *arg);
void *update_thread(void *arg);
void *add_thread(void *arg);
void *delete_thread(void *arg);

#endif
