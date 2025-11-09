#!/bin/bash

# File to store phonebook data
PHONEBOOK="phonebook.txt"

#--------------------------------------------
# CREATE : Create phonebook file if not exists
#--------------------------------------------
CREATE() {
    if [ -f "$PHONEBOOK" ]; then
        echo -e "\nPhonebook already exists!"
    else
        touch "$PHONEBOOK"
        echo -e "ID\tFirstName\tLastName\tPhone" > "$PHONEBOOK"
        echo -e "\nPhonebook created successfully!"
    fi
}

#--------------------------------------------
# Validation Functions
#--------------------------------------------
validate_name() {
    [[ "$1" =~ ^[A-Za-z]+$ ]]
}

validate_phone() {
    [[ "$1" =~ ^[0-9]{10}$ ]]
}

#--------------------------------------------
# ADD : Add a new record to phonebook
#--------------------------------------------
ADD() {
    if [ ! -f "$PHONEBOOK" ]; then
        echo -e "\nFile not found! Please create the phonebook first."
        return
    fi

    # Auto-generate ID
    if [ $(wc -l < "$PHONEBOOK") -le 1 ]; then
        id=1
    else
        id=$(( $(tail -n +2 "$PHONEBOOK" | cut -f1 | sort -n | tail -1) + 1 ))
    fi

    # Input and validate first name
    while true; do
        echo -e "\nEnter First Name:"
        read fname
        if validate_name "$fname"; then break
        else echo "Invalid first name! Only letters allowed."; fi
    done

    # Input and validate last name
    while true; do
        echo -e "Enter Last Name:"
        read lname
        if validate_name "$lname"; then break
        else echo "Invalid last name! Only letters allowed."; fi
    done

    # Input and validate phone
    while true; do
        echo -e "Enter Phone Number (10 digits):"
        read phone
        if validate_phone "$phone"; then
            if grep -q "$phone" "$PHONEBOOK"; then
                echo "This phone number already exists!"
            else
                break
            fi
        else
            echo "Invalid phone number! Please enter again."
        fi
    done

    # Append new record
    echo -e "$id\t$fname\t$lname\t$phone" >> "$PHONEBOOK"
    echo -e "\nRecord added successfully!"
}

#--------------------------------------------
# SEARCH : Display matches by name or phone
#--------------------------------------------
SEARCH() {
    if [ ! -f "$PHONEBOOK" ]; then
        echo -e "\nPhonebook not found!"
        return
    fi

    echo -e "\nEnter Name or Phone Number to Search:"
    read key

    grep -i "$key" "$PHONEBOOK" > temp.txt
    if [ -s temp.txt ]; then
        echo -e "\nMatching Records:\n"
        column -t -s $'\t' temp.txt
    else
        echo -e "\nNo matching record found!"
    fi
    rm -f temp.txt
}

#--------------------------------------------
# SORT : Sort phonebook by Last Name
#--------------------------------------------
SORT_PHONEBOOK() {
    if [ ! -f "$PHONEBOOK" ]; then
        echo -e "\nPhonebook not found!"
        return
    fi

    if [ $(wc -l < "$PHONEBOOK") -le 1 ]; then
        echo -e "\nPhonebook is empty!"
        return
    fi

    # Keep header and sort rest by 3rd field (LastName)
    {
        head -n 1 "$PHONEBOOK"
        tail -n +2 "$PHONEBOOK" | sort -k3
    } > sorted.txt

    mv sorted.txt "$PHONEBOOK"
    echo -e "\nPhonebook sorted by Last Name successfully!"
}

#--------------------------------------------
# DELETE : Remove a record by ID
#--------------------------------------------
DELETE() {
    if [ ! -f "$PHONEBOOK" ]; then
        echo -e "\nPhonebook not found!"
        return
    fi

    echo -e "\nEnter ID to Delete:"
    read del_id

    if grep -q "^$del_id" "$PHONEBOOK"; then
        {
            head -n 1 "$PHONEBOOK"
            grep -v "^$del_id" "$PHONEBOOK" | tail -n +2
        } > temp.txt
        mv temp.txt "$PHONEBOOK"
        echo -e "\nRecord deleted successfully!"
    else
        echo -e "\nNo record found with ID: $del_id"
    fi
}

#--------------------------------------------
# VIEW : Display all records (for reference)
#--------------------------------------------
VIEW() {
    if [ ! -f "$PHONEBOOK" ]; then
        echo -e "\nFile not found!"
        return
    fi

    if [ ! -s "$PHONEBOOK" ]; then
        echo -e "\nPhonebook is empty!"
    else
        echo -e "\nAll Records:\n"
        column -t -s $'\t' "$PHONEBOOK"
    fi
}

#--------------------------------------------
# MENU : Main Loop
#--------------------------------------------
while true; do
    echo -e "\n=========== PHONEBOOK MENU ==========="
    echo "CREATE : Create a new phonebook file"
    echo "ADD    : Add a new record"
    echo "SEARCH : Search by name or phone number"
    echo "SORT   : Sort phonebook by last name"
    echo "DELETE : Delete a record by ID"
    echo "VIEW   : View all records"
    echo "EXIT   : Exit the program"
    echo -e "======================================"
    echo "Enter your choice:"
    read choice

    case $choice in
        "CREATE") CREATE ;;
        "ADD") ADD ;;
        "SEARCH") SEARCH ;;
        "SORT") SORT_PHONEBOOK ;;
        "DELETE") DELETE ;;
        "VIEW") VIEW ;;
        "EXIT") echo -e "\nExiting Phonebook..."; break ;;
        *) echo -e "\nInvalid choice! Try again." ;;
    esac
done
