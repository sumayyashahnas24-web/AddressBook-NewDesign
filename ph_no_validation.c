#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include "contact.h"
int validate_ph_no(AddressBook *addressBook,char* phone)
   {
	    if(strlen(phone) != 10)
	       {
		        printf("phone number must contain 10 digits\n");

		        return 0;
	        }
	    for(int i=0;i<10;i++)
	       {
		       if(!isdigit(phone[i]))
		       {
			        printf("phone number must contain only digits\n");
		            return 0;
	            }
	        }
	    for(int i=0;i<addressBook->contactCount;i++)
	       {
		        if(strcmp(addressBook->contacts[i].phone,phone)==0)

		       {
		
			        printf("This number is already exist\n");
			        return 0;
           	    }
	        }

	    return 1;
}

