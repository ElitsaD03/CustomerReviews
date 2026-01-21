#include <cs50.h>
#include <stdio.h>

#define MAX_REVIEWS 100

typedef struct
{
    string cust_name;
    string prod_name;
    int rating;
    string comment;
} review;

int main(void)
{
    review reviews[MAX_REVIEWS];
    int total_reviews = 0;
    string choice;

    do
    {
        int n;

        // Ask how many reviews to add (at least 1)
        do
        {
            n = get_int("How many customer reviews would you like to enter?: ");
        }
        while (n <= 0);

        // Prevent overflow
        if (total_reviews + n > MAX_REVIEWS)
        {
            printf("Cannot add that many reviews. Maximum reached.\n");
            break;
        }

        for (int i = 0; i < n; i++)
        {
            printf("\n=== Review %i ===\n", total_reviews + 1);

            reviews[total_reviews].cust_name = get_string("Customer name: ");
            reviews[total_reviews].prod_name = get_string("Product name: ");

            // Correct rating validation
            do
            {
                reviews[total_reviews].rating = get_int("Rating (1-5): ");
            }
            while (reviews[total_reviews].rating < 1 || reviews[total_reviews].rating > 5);

            reviews[total_reviews].comment = get_string("Customer comment: ");

            total_reviews++;
        }

        // Ask if user wants to add more reviews
        do
        {
            choice = get_string("Would you like to add more reviews? (y/n): ");
        }
        while (choice[0] != 'y' && choice[0] != 'Y' &&
               choice[0] != 'n' && choice[0] != 'N');

    }
    while (choice[0] == 'y' || choice[0] == 'Y');

    // Print ALL reviews
    printf("\n===== All Customer Reviews =====\n");

    for (int i = 0; i < total_reviews; i++)
    {
        printf("\nReview %i\n", i + 1);
        printf("Name: %s\n", reviews[i].cust_name);
        printf("Product: %s\n", reviews[i].prod_name);
        printf("Rating: ");

        for (int j = 0; j < reviews[i].rating; j++)
        {
            printf("★");
        }

        for (int j = reviews[i].rating; j < 5; j++)
        {
            printf("☆");
        }

        printf("\n");
        printf("Comment: %s\n", reviews[i].comment);
    }

    return 0;
}
