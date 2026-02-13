/*

  name: Adithyan m b
  date: 04/08/25
  title: Address book
  

*/

#include <stdio.h>
#include "contact.h"
#include <string.h>
#include <ctype.h>

/* Function definitions */
void get_data_from_file(struct Address_book *addressbook)
{

    FILE *fptr=fopen("Address_book.csv","r");                            //if address_book.csv is already present , read contats  from there 
    if(fptr==NULL)                                                      // and add to address of addressbook structure
    {
        printf("File opening failure \n");
        return ;
    }
    fscanf(fptr,"#%d\n",&addressbook->contact_count);
    for(int i=0;i<addressbook->contact_count;i++)
       fscanf(fptr,"%[^,],%[^,],%[^\n]\n",addressbook->contact_details[i].Name,addressbook->contact_details[i].Mobile_number,addressbook->contact_details[i].Mail_ID);

 fclose(fptr);
}

// INPUT VALIDATIONS 
char * name_validation(char name[])
{
        int flag;
     
                                               //takes input from user , checks if its a valid name
      do                                       // if(valid name) =>  return the name string
      {                                        // else           => takes input again
          
          printf("enter name: ");
          scanf(" %[^\n]",name);
          
          int size=strlen(name);
          flag=1;
          for(int i=0;i<size;i++)
           {
               if(!isalnum(name[i]) && !(name[i]==' '))
                 {
                     flag=0;
                     break;
                }
                
           }
           
          if(flag==1 && isalpha(name[0]))
                 return name;
  
         else 
            flag=0;
            printf("\nInvalid name !, please use only alphabets and numbers(start with alpabets)\n \n ");
           
      } while(flag==0);
           
    
}

char* mobile_number_validation(char str[])
{
  int flag;                                                             // takes input from user , checks if its a valid mobile_number
  do                                                                    // if(valid mobile_number) => returns mobile_number string
  {                                                                     //  else                   =>  takes input again
       printf("enter mobile_number: ");
          scanf(" %[^\n]",str);

         int size=strlen(str);     
           flag=1;

         
          for(int i=0;i<size;i++)
          {
              if(!isdigit(str[i]))
                {
                    flag=0;
                    break;
                }
          }

            if(flag==1 && size==10 && (str[0]>='6'&& str[0]<='9'))
               return str;

                else
                {
                  flag=0;
                   printf(" \nInvalid Mobile_number, only 10 digits allowed (starting from 6-9)\n \n");
                }

  }while(flag==0);

}

char* email_validation(char email[])
{
          int rate_count;                                                  // takes input from user , checks if its a valid email
          int dot_count;                                                   // if(valid mobile_number) => returns email string
          int flag;                                                        //  else                   =>  takes input again
          int flag2;
          int com_check;
          int start,end;
     do{ 
           rate_count=0;
           dot_count=0;
           flag=1;
           start=0;
           end=0;
           com_check=1;
          

          printf("Enter email id: ");
           scanf(" %[^\n]",email);

        int size=strlen(email);
        if(strlen(email) < 7)
         {
          printf("\nInavlid Email ID, please try againn! \n \n ");
          continue;

         } 

        for(int i=0;i<size;i++)
        {
          email[i]=tolower(email[i]);

          if(email[i]=='@')
          { if(rate_count==0)
              start=i;
          rate_count++;
          }
          

          if(email[i]=='.')
          { if(dot_count==0)
              end=i;
          dot_count++;
          }

          if(!isalnum(email[i]) && !(email[i]=='@') && !(email[i]=='.'))
              flag=0;
        }
        
        int position=size-3; 
        int com_check=strcmp(email+position,"com");

        int flag2=1;
        for(int i=start+1;i<end;i++)
          { 
            
            if(!isalpha(email[i]))
              {
                  flag2=0;
                  break;
              } 
          }
        if(rate_count==1 && dot_count==1 && flag==1 && !com_check && flag2 && isalpha(email[0]) && start<end && end-start>=2)
          return email;

          else
          printf("\nInavlid Email ID, please try againn! \n \n ");
        }
        while(rate_count!=1 || dot_count!=1 || flag!=1 || com_check || !flag2 || !isalpha(email[0]) || !(end-start>=2) );
          

  
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                 SEARCH 

int mobile_number_search(char mobile_number[],struct Address_book *addressbook)
{                                                        
  for(int i=0;i<addressbook->contact_count;i++)                       
      if(!(strcmp(addressbook->contact_details[i].Mobile_number,mobile_number)))                   //search based on mobile
              return i;                                                                             //if found :return array index
                                                                                                    //else return -1
          return -1;

}

int email_search(char email[],struct Address_book *addressbook)
{                                               
  for(int i=0;i<addressbook->contact_count;i++)                                       //search based on  email di
      if(!(strcmp(addressbook->contact_details[i].Mail_ID,email)))                    //if found : return array index
             return i;                                                                //else : return -1

        return -1;
      
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

int create_contact(struct Address_book *addressbook)
{
    char name[32];
    char mobile_number[11];                                               
    char email_id[35];  
                                                    
    printf("\n\nCREATING A NEW CONTACT \n \n");                               

    strcpy(addressbook->contact_details[addressbook->contact_count].Name , name_validation(name));  //valiadted name added to address book
    


    if(mobile_number_search( mobile_number_validation( mobile_number),addressbook)!=-1) //checking if mobile number is unique or not
       {     
            char chance='N'; 
            getchar(); 
            printf("\n Mobile number already in the contact book \n \n ");        //if not unique , giving user another chance to enter mobile number
            printf(" \n Do you want to try adding Mobile number Agian ? (Y/N) ? (Y/N) \n");
            scanf("%c",&chance);
            if(chance=='Y' || chance=='y')
           {

            if(mobile_number_search( mobile_number_validation( mobile_number),addressbook)!=-1)
                {
                    printf("\n Mobile number already in the contact book \n \n ");       //if user give an duplicate mobile for the  second time, exit the function
                    return 0;
                }   
            }
             else
                return 0;
       } 
     strcpy(addressbook->contact_details[addressbook->contact_count].Mobile_number ,mobile_number);        //if mobile number is unique, it is added to address book



    if(email_search( email_validation(email_id),addressbook)!=-1) //checking if  email id is unique or not
       {   char chance='N';  
           getchar();
           printf("\n Email ID already in the contact book \n \n");              //if not unique , giving user another chance to enter email id
           printf(" \n Do you want to try adding Email ID Agian ? (Y/N) \n");
           scanf("%c",&chance);
            if(chance=='Y' || chance=='y')
                {
                  if(email_search( email_validation(email_id),addressbook)!=-1)
                  {
                      printf("\n Email ID already in the contact book \n \n ");    //if user gives an duplicate email id for the  second time, exit the function
                      return 0;
                  } 
                }  

                else
                return 0;
            
       } 
     strcpy(addressbook->contact_details[addressbook->contact_count].Mail_ID ,email_id );  //if email id is unique, it is added to address book
          
    addressbook->contact_count++;   //address book contact count increased by one.
    
     printf("\n**************** Contact added successfully ***************\n \n");

   
    
    return 0;
}
void list_contacts(struct Address_book *addressbook)
{
                                                                             // list_contacts shows all the conatact stored in struct array
    if(addressbook->contact_count==0)
       {
            printf("\n Empty adress book, nothing to List \n ");              //checking if addressbook is empty
            return ;
       }   

    printf("\n \n-----------CONTACT LIST------------- \n");
    for(int i=0;i<addressbook->contact_count;i++)
      {      
             printf("CONTACT NO: %d \n",i+1) ;                                 //if addressbook not emoty , lisitng the contacts
             printf("Name : %s \n",addressbook->contact_details[i].Name);
             printf("Mobile_number : %s \n",addressbook->contact_details[i].Mobile_number);
             printf("Mail_ID : %s \n",addressbook->contact_details[i].Mail_ID);
           
                printf("\n \n");
      }

  printf("\n*******************************\n \n"); 
   

}

int search_contacts(struct Address_book *addressbook)
{
  int index;
  char name[32];                                           //search_contacts  search for a particular contact based on name or mobile_number or email
  char mobile_number[11];
  char email_id[35];
  int option;
      if(addressbook->contact_count==0)
       {
            printf("\n Empty adress book, nothing to Search \n ");      //checking if addressbook is empty
            return -1 ;
       }  

  printf("\n \n-----------SEARCH  CONTACT-----------\n");
  printf("\nSearch using : \n  1.Name  \n  2.Mobile_number  \n  3.Email_id \n  4.Exit \n");
 if( scanf("%d",&option)!=1)                                                                            //asking the way to search
    {
        printf("Invalid input\n");
        getchar();
        return 0;
    }    

  switch(option)
  {
       case 1: printf("\n\n---------SEARCH BY NAME------ \n");
                strcpy(name,name_validation(name));      //checking if given input is a valid name 
                int found_flag=0;                   
                    
                         for(int i=0;i<addressbook->contact_count;i++)                                                   
                         {
                            if(!strcmp(addressbook->contact_details[i].Name,name))                       // printing a all matching contact details
                             {    if(found_flag==0)
                                  {
                                      printf(" \n-----------Contact found----------- \n\n");
                                      found_flag=1;
                                  }
                                 printf("CONTACT NO: %d \n",i+1) ;   
                                 printf("Name : %s \n",addressbook->contact_details[i].Name);
                                 printf("Mobile_number : %s \n",addressbook->contact_details[i].Mobile_number);
                                 printf("Mail_ID : %s \n",addressbook->contact_details[i].Mail_ID);
           
                                printf("\n \n");
                             }
                         }
                          
                  
                  if(found_flag==0)
                  {
                          printf("\nXXXXXXXXXXXX contact not found XXXXXXXXXXXX \n");                               //if no match found
                          return -1;

                  }

                break;

       case 2: printf("\n\n---------SEARCH BY MOBILE_NUMBER------ \n");
               strcpy(mobile_number,mobile_number_validation(mobile_number));    //validated input from user is copied to mobile number
               index=mobile_number_search( mobile_number,addressbook);   //searching for a match and the index of array at which is found is returned
               if ( index !=-1)                    //checking if index is -1 (not found condition)
                {
                                
                        printf(" \n-----------Contact found-----------\n\n");
                        printf("Name : %s \n",addressbook->contact_details[index].Name);
                        printf("Mobile_number : %s \n",addressbook->contact_details[index].Mobile_number);              //printing the contact 
                        printf("Mail_ID : %s \n",addressbook->contact_details[index].Mail_ID); 
                        printf("\n*******************************\n \n");
                        return index;

                }
                else
                {
                    printf("\nXXXXXXXXXXXX contact not found XXXXXXXXXXXX \n");
                    return index;
                }
                
             
      case 3: printf("\n\n---------SEARCH BY EMAIL_ID------ \n");
              strcpy(email_id,email_validation(email_id));  //validated input if from user is copied to email id
              index= email_search( email_id,addressbook); //searching for a match and the index of array at which is found is returned
              if( index !=-1)               //checking if index is -1 (not found condition)   
              {

                        printf(" \n-----------Contact found----------- \n\n");
                        printf("Name : %s \n",addressbook->contact_details[index].Name);
                        printf("Mobile_number : %s \n",addressbook->contact_details[index].Mobile_number);   //printing the contact 
                        printf("Mail_ID : %s \n",addressbook->contact_details[index].Mail_ID); 
                         printf("\n*******************************\n \n"); 
                        return index;
              } 
               else
                {
                    printf("\nXXXXXXXXXXXX contact not found XXXXXXXXXXXX \n");
                    return index;
                }                   
                      
                
      default: printf("\n EXIT \n");  
               return 0;        

                 

  }

   printf("\n*******************************\n \n");
    
}
int edit_contact(struct Address_book *addressbook)
{
  char name[32];
  char mobile_number[11];
  char email_id[35];
  int option;
  int edit_search_option;
  int index;
      if(addressbook->contact_count==0)
       {
            printf("\n Empty adress book, nothing to Edit \n ");        //checking if addressbook is empty
            return 0 ;
       }  

   printf("\n \n-----------EDIT A CONTACT----------- \n");
        printf("\n How do you want to search the contact to be searched? \n");    //asking the way the contact to be searched 
        printf("\nSearch using : \n  1.Name  \n  2.Mobile_number  \n  3.Email_id \n  4.Exit \n");
       if( scanf("%d",&edit_search_option)!=1)
          {
        printf("Invalid input\n");
        getchar();
        return 0;
        }  
        switch(edit_search_option)
        {
              case 1: printf("\n\n---------SEARCH BY NAME------ \n");
                        strcpy(name,name_validation(name));      //validated input from user is copied to name
                         int found_flag=0;   
                         int i;
                                for( i=0;i<addressbook->contact_count;i++)
                                {
                                    if(!strcmp(addressbook->contact_details[i].Name,name))
                                    {   if(found_flag==0)
                                      {
                                         printf(" \n-----------Contact found----------- \n\n");
                                         found_flag=1;
                                      }
                                        printf("CONTACT NO: %d \n",i+1) ;                               //printing all contacts with matching names
                                        printf("Name : %s \n",addressbook->contact_details[i].Name);
                                        printf("Mobile_number : %s \n",addressbook->contact_details[i].Mobile_number);
                                        printf("Mail_ID : %s \n",addressbook->contact_details[i].Mail_ID);
                  
                                        printf("\n \n");
                                       
                                    }
                                }
                               
                                if(found_flag==1)
                              {
                                  printf("Which contact you want to edit (enter \"(conatact no:)\") "); //asking your to select the contact to be edited
                                int temp;
                                scanf("%d",&temp);
                                index=temp-1;         
                                break;

                              }  
                                
                         if(found_flag==0)
                          {
                                  printf("\nXXXXXXXXXXXX contact not found XXXXXXXXXXXX \n");
                                  index=-1;
                                  break;

                          }
               case 2: printf("\n\n---------SEARCH BY MOBILE_NUMBER------ \n");
                      strcpy(mobile_number,mobile_number_validation(mobile_number));//validated input from user is copied to mobile number
                      index=mobile_number_search( mobile_number,addressbook);  //searching for a match and the index of array at which is found is returned
                      if ( index !=-1)                     //checking if index is -1 (not found condition)   
                        {
                                        
                                printf(" \n-----------Contact found-----------\n\n"); //printing contact with matching mobile_number
                                printf("Name : %s \n",addressbook->contact_details[index].Name);
                                printf("Mobile_number : %s \n",addressbook->contact_details[index].Mobile_number);  
                                printf("Mail_ID : %s \n",addressbook->contact_details[index].Mail_ID); 
                                break;

                        }
                        else
                        {
                            printf("\nXXXXXXXXXXXX contact not found XXXXXXXXXXXX \n");
                            break;
                        }   

               case 3: printf("\n\n---------SEARCH BY EMAIL_ID------ \n");
                      strcpy(email_id,email_validation(email_id));  //validated input from user is copied to email id
                      index= email_search( email_id,addressbook);  //searching for a match and the index of array at which is found is returned
                      if( index !=-1)                                 //checking if index is -1 (not found condition) 
                      {

                                printf(" \n-----------Contact found----------- \n\n");
                                printf("Name : %s \n",addressbook->contact_details[index].Name);
                                printf("Mobile_number : %s \n",addressbook->contact_details[index].Mobile_number); //printng cotact with matching email id
                                printf("Mail_ID : %s \n",addressbook->contact_details[index].Mail_ID);  
                                break;
                      } 
                      else
                        {
                            printf("\nXXXXXXXXXXXX contact not found XXXXXXXXXXXX \n");
                             break;
                        }                   
                          

        }
                


                
  if(index>=0 && index<=addressbook->contact_count)  // if the conatct neededd to edited is found
  {
    printf("\n\n------------ What do you want to change ?------------- \n 1.name    2.mobile_number    3.email    4.Edit all three \n");  //asking which all fields to be edited
    if(scanf("%d",&option)!=1)
      {
        printf("Invalid input\n");
        getchar();
        return 0;
    }  

    switch(option)
    {
      case 1: strcpy(addressbook->contact_details[index].Name , name_validation(name));               //editing name of the contact
               break;

      case 2:    if(mobile_number_search( mobile_number_validation( mobile_number),addressbook)!=-1)    //editng mobile number of contact
                    {      char chance; 
                             getchar();
                          printf("\n Mobile number already in the contact book \n \n ");
                          printf(" \n Do you want to try adding Mbile number Agian ? (Y/N) ? (Y/N) \n");      //if user enters same mobile number again
                          scanf("%c",&chance);                                                                  // giving a second chance to enter the number
                          if(chance=='Y' || chance=='y')
                          {
                            if(mobile_number_search( mobile_number_validation( mobile_number),addressbook)!=-1)
                              {
                                  printf("\nXXXXXXXXXXXX  Mobile number already in the contact book XXXXXXXXXXXX  \n \n ");
                                  return 0;
                              }   
                          }  
                            else
                            return 0;
                    } 
                      
                   strcpy(addressbook->contact_details[index].Mobile_number ,mobile_number);            
                   break;  

      case 3:  if(email_search( email_validation(email_id),addressbook)!=-1) //editng mobile number of contact
            {    char chance;  
                 getchar();
                printf("\n Email ID already in the contact book \n \n");        //if the user enters the same email id again
                printf(" \n Do you want to try adding Email ID Agian ? (Y/N) \n");   // giving a second chance to enter the email id
                scanf("%c",&chance);
                  if(chance=='Y' || chance=='y')
                  {
                      if(email_search( email_validation(email_id),addressbook)!=-1)
                          {
                              printf("\nXXXXXXXXXXXX  Email ID already in the contact book XXXXXXXXXXXX \n \n ");
                              return 0;
                          } 
                     }    
                    else
                      return 0;

            } 
              strcpy(addressbook->contact_details[index].Mail_ID , email_id);                               //editing name,mobile_number and email individually 
              break;      
                                                                                                                  // or all the three at once.
      case 4: strcpy(addressbook->contact_details[index].Name , name_validation(name));

              if(mobile_number_search( mobile_number_validation( mobile_number),addressbook)!=-1)
                    {      char chance='n'; 
                              getchar();
                          printf("\n Mobile number already in the contact book \n \n ");
                          printf(" \n Do you want to try adding Mbile number Agian ? (Y/N) ?  \n");            
                          scanf("%c",&chance);
                          if(chance=='Y' || chance=='y')
                          {
                            if(mobile_number_search( mobile_number_validation( mobile_number),addressbook)!=-1)
                            {
                                printf("\nXXXXXXXXXXXX  Mobile number already in the contact book XXXXXXXXXXXX \n \n ");
                                return 0;
                            } 
                           }

                            else
                            return 0;
                    } 
              strcpy(addressbook->contact_details[index].Mobile_number ,mobile_number);

               if(email_search( email_validation(email_id),addressbook)!=-1)
            {    char chance='n';  
                  getchar();
                printf("\n Email ID already in the contact book \n \n");
                printf(" \n Do you want to try adding Email ID Agian ? (Y/N) \n");
                scanf("%c",&chance);
                  if(chance=='Y' || chance=='y')
                  { 
                    if(email_search( email_validation(email_id),addressbook)!=-1)
                    {
                        printf("\n XXXXXXXXXXXX Email ID already in the contact book XXXXXXXXXXXX \n \n ");
                        return 0;
                    } 
                  }  
                    else
                    return 0;

            } 
            strcpy(addressbook->contact_details[index].Mail_ID , email_id);
              break;

    default: printf("\n EXIT");
             return 0;


    }
    printf("\n**************** Contact edited successfully ***************\n \n");
  }
  
    else
    {
      printf("Invalid input");
    }

    return 0;
    
}

int delete_contact(struct Address_book *addressbook)
{
   char name[32];
  char mobile_number[11];
  char email_id[35];
  int delete_search_option;
  int index;
      if(addressbook->contact_count==0)
       {
            printf("\n Empty adress book, nothing to Delete \n ");              //checking if addressbook is empty
            return 0;
       }  
   printf("\n \n DELETE A CONTACT \n");
    printf("\n How do you want to search the contact to be searched? \n");
        printf("\nSearch using : \n  1.Name  \n  2.Mobile_number  \n  3.Email_id \n  4.Exit \n");
       if( scanf("%d",&delete_search_option)!=1)
         {
        printf("Invalid input\n");
        getchar();
        return 0;
       }  
 
        switch(delete_search_option)
        {
              case 1: printf("\n\n---------SEARCH BY NAME------ \n");
                        strcpy(name,name_validation(name));    
                         int found_flag=0;   
                                    
                                for(int i=0;i<addressbook->contact_count;i++)
                                {
                                    if(!strcmp(addressbook->contact_details[i].Name,name))
                                    {   if(found_flag==0)
                                      {
                                         printf(" \n-----------Contact found----------- \n\n");
                                         found_flag=1;
                                      }
                                        printf("CONTACT NO: %d \n",i+1) ;                               //printing all contacts with matching names
                                        printf("Name : %s \n",addressbook->contact_details[i].Name);
                                        printf("Mobile_number : %s \n",addressbook->contact_details[i].Mobile_number);
                                        printf("Mail_ID : %s \n",addressbook->contact_details[i].Mail_ID);
                  
                                        printf("\n \n");
                                    }
                                }
                               
                                if(found_flag==1)
                              {
                                  printf("Which contact you want to Delete (enter \"(conatact no:)\") "); //asking your to select the contact to be edited
                                int temp;
                                scanf("%d",&temp);
                                index=temp-1;          // index to be edited = contact no: -1
                                break;

                              }  
                                
                         if(found_flag==0)
                          {
                                 index=-1;
                                  break;

                          }
               case 2: printf("\n\n---------SEARCH BY MOBILE_NUMBER------ \n");
                      strcpy(mobile_number,mobile_number_validation(mobile_number));       
                      index=mobile_number_search( mobile_number,addressbook);
                       break;
                        

               case 3: printf("\n\n---------SEARCH BY EMAIL_ID------ \n");
                      strcpy(email_id,email_validation(email_id));  
                      index= email_search( email_id,addressbook);
                      break;

        }
                


      
  if(index>=0 && index<=addressbook->contact_count)
  {
           for(int i=index;i<(addressbook->contact_count)-1;i++) 
                 addressbook->contact_details[i]= addressbook->contact_details[i+1];     //if valid index is returned by search function, then all i th element
                addressbook->contact_count--;                                             // is swapped with i+1 th element and contact_count is reduced by 1.
                
            printf("\n**************** Contact deleted successfully ***************\n \n");


  }

  else
  {
     printf("\nXXXXXXXXXXXX contact not found XXXXXXXXXXXX \n");
     printf("\ncontact cannot be deleted \n\n");
  }
  

  
    return 0;
    
}
int save_contacts(struct Address_book *addressbook)
{
   FILE *fptr=fopen("Address_book.csv","w");                // open file in write mode, add all the contact to Address_book.csv
   
     fprintf(fptr,"#%d\n",addressbook->contact_count);
     for(int i=0;i<addressbook->contact_count;i++)
        fprintf(fptr,"%s,%s,%s\n",addressbook->contact_details[i].Name,addressbook->contact_details[i].Mobile_number,addressbook->contact_details[i].Mail_ID);

   fclose(fptr);
    return 0;

}