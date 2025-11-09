#!/bin/bash

# File to store address book data
ADDR_BOOK="addressbook.txt"

#--------------------------------------------
# CREATE : Create address book if not exists
#--------------------------------------------
CREATE() {
    if [ -f "$ADDR_BOOK" ]; then
        echo -e "\nAddress book already exists!"
    else
        touch "$ADDR_BOOK"
        echo "ID:Name:Phone:Email" > "$ADDR_BOOK"
        echo -e "\nAddress book created successfully!"
    fi
}

#--------------------------------------------
# Validation Functions
#--------------------------------------------
validate_name() {
    [[ "$1" =~ ^[A-Za-z\ ]+$ ]]
}

validate_phone() {
    [[ "$1" =~ ^[0-9]{10}$ ]]
}

validate_email() {
    [[ "$1" =~ ^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}$ ]]
}

#--------------------------------------------
# ADD : Add new entry to the address book
#--------------------------------------------
ADD() {
    if [ ! -f "$ADDR_BOOK" ]; then
        echo -e "\nAddress book not found! Create one first."
        return
    fi

    # Generate auto ID
    if [ $(wc -l < "$ADDR_BOOK") -le 1 ]; then
        id=1
    else
        id=$(( $(tail -n +2 "$ADDR_BOOK" | cut -d':' -f1 | sort -n | tail -1) + 1 ))
    fi

    # Input Name
    while true; do
        echo -e "\nEnter Name:"
        read name
        if validate_name "$name"; then break
        else echo "Invalid name! Use only letters and spaces."; fi
    done

    # Input Phone
    while true; do
        echo -e "Enter Phone Number (10 digits):"
        read phone
        if validate_phone "$phone"; then
            if grep -q ":$phone:" "$ADDR_BOOK"; then
                echo "This phone number already exists!"
            else
                break
            fi
        else
            echo "Invalid phone number! Try again."
        fi
    done

    # Input Email
    while true; do
        echo -e "Enter Email ID:"
        read email
        if validate_email "$email"; then break
        else echo "Invalid email! Try again."; fi
    done

    # Append to file
    echo "$id:$name:$phone:$email" >> "$ADDR_BOOK"
    echo -e "\nRecord added successfully!"
}

#--------------------------------------------
# SEARCH : Search by name, phone, or email
#--------------------------------------------
SEARCH() {
    if [ ! -f "$ADDR_BOOK" ]; then
        echo -e "\nAddress book not found!"
        return
    fi

    echo -e "\nEnter Name, Phone, or Email to Search:"
    read key

    grep -i "$key" "$ADDR_BOOK" > temp.txt
    if [ -s temp.txt ]; then
        echo -e "\nMatching Records:\n"
        column -t -s ':' temp.txt
    else
        echo -e "\nNo matching record found!"
    fi
    rm -f temp.txt
}

#--------------------------------------------
# DISPLAY : Show all records
#--------------------------------------------
DISPLAY() {
    if [ ! -f "$ADDR_BOOK" ]; then
        echo -e "\nAddress book not found!"
        return
    fi

    if [ ! -s "$ADDR_BOOK" ]; then
        echo -e "\nAddress book is empty!"
    else
        echo -e "\nAll Records:\n"
        column -t -s ':' "$ADDR_BOOK"
    fi
}

#--------------------------------------------
# REMOVE : Delete a record by ID
#--------------------------------------------
REMOVE() {
    if [ ! -f "$ADDR_BOOK" ]; then
        echo -e "\nFile not found!"
        return
    fi

    echo -e "\nEnter ID to Remove:"
    read rid

    if grep -q "^$rid:" "$ADDR_BOOK"; then
        {
            head -n 1 "$ADDR_BOOK"
            grep -v "^$rid:" "$ADDR_BOOK" | tail -n +2
        } > temp.txt
        mv temp.txt "$ADDR_BOOK"
        echo -e "\nRecord deleted successfully!"
    else
        echo -e "\nNo record found with ID: $rid"
    fi
}

#--------------------------------------------
# EDIT : Modify an existing record by ID
#--------------------------------------------
EDIT() {
    if [ ! -f "$ADDR_BOOK" ]; then
        echo -e "\nAddress book not found!"
        return
    fi

    echo -e "\nEnter ID to Edit:"
    read eid

    if ! grep -q "^$eid:" "$ADDR_BOOK"; then
        echo -e "\nNo record found with ID: $eid"
        return
    fi

    echo -e "\nExisting Record:"
    grep "^$eid:" "$ADDR_BOOK"

    echo -e "\nEnter New Name:"
    read new_name
    echo -e "Enter New Phone (10 digits):"
    read new_phone
    echo -e "Enter New Email:"
    read new_email

    # Replace record
    sed -i "/^$eid:/c\\$eid:$new_name:$new_phone:$new_email" "$ADDR_BOOK"
    echo -e "\nRecord updated successfully!"
}

#--------------------------------------------
# MENU : Main Program Loop
#--------------------------------------------
while true; do
    echo -e "\n========== ADDRESS BOOK MENU =========="
    echo "CREATE : Create a new address book file"
    echo "ADD    : Add a new record"
    echo "SEARCH : Search records"
    echo "DISPLAY: Display all records"
    echo "REMOVE : Delete a record"
    echo "EDIT   : Modify an existing record"
    echo "EXIT   : Exit the program"
    echo -e "======================================"
    echo "Enter your choice:"
    read choice

    case $choice in
        "CREATE") CREATE ;;
        "ADD") ADD ;;
        "SEARCH") SEARCH ;;
        "DISPLAY") DISPLAY ;;
        "REMOVE") REMOVE ;;
        "EDIT") EDIT ;;
        "EXIT") echo -e "\nExiting Address Book..."; break ;;
        *) echo -e "\nInvalid choice! Please try again." ;;
    esac
done
