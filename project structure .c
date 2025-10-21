#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_ITEMS 200
#define MAX_CART 100

struct Product {
    int id;
    char name[100];
    char category[50];
    int price;
};

struct CartItem {
    int productId;
    int quantity;
};

struct Product products[MAX_ITEMS];
int productCount = 0;
struct CartItem cart[MAX_CART];
int cartCount = 0;


void loadProducts();
void registerUser();
int login();
void showCategories();
void showProductsByCategory(char category[]);
struct Product getProductById(int id);
void addToCart(int id, int qty);
void checkout();
void drawLine(int length);


void loadProducts() {
    int id = 1;


    char *pantry[] = {
        "Chinigura Rice - 1kg", "Miniket Rice - 1kg", "Basmati Rice - 1kg", "Brown Rice - 1kg",
        "Masoor Dal - 1kg", "Moog Dal - 1kg", "Moist Soya Bean Oil - 1L", "Mustard Oil - 1L",
        "Wheat Flour (atta) - 1kg", "Maida - 1kg", "Shuji - 1kg", "White Sugar - 1kg",
        "Salt - 1kg", "Tomato Ketchup - 350g", "Beef - 1kg", "Boneless Chicken Breast - 1kg",
        "Liquid Milk - 1L", "Powder Milk - 1kg", "Eggs - 12 pcs", "Ghee - 100g"
    };
    int pantryPrices[] = {150, 90, 560, 115, 140, 140, 190, 360, 60, 75, 100, 110, 35, 125, 740, 650, 120, 900, 190, 190};
    for(int i=0;i<20;i++) {
        products[productCount++] = (struct Product){id++, "", "Pantry", pantryPrices[i]};
        strcpy(products[productCount-1].name, pantry[i]);
    }

    char *snacks[] = {
        "Water - 500ml", "Coke - 500ml", "Lichi Drink - 250ml", "Lassi - 250ml", "Mango Juice - 250ml",
        "Energy Drink - 250ml", "Orange Juice - 250ml", "Potato Chips - 1 pack", "Chicken Nuggets - 20 pcs",
        "Chicken Sausage - 300g", "Meat Balls - 400g", "Frozen Samosa - 250g", "Instant Noodles - 12 pcs",
        "Dalmoth - 300g", "Chanachur - 250g", "Chocolate Chips Cookies - 200g", "Cadbury Dairy Milk - 55g",
        "Multi Fruit Chocolate - 170g", "Yogurt Drink Strawberry - 50ml", "Tea Pack - 200g"
    };
    int snacksPrices[] = {25, 60, 35, 50, 30, 30, 25, 20, 240, 200, 280, 200, 240, 115, 100, 400, 150, 495, 50, 100};
    for(int i=0;i<20;i++) {
        products[productCount++] = (struct Product){id++, "", "Snacks", snacksPrices[i]};
        strcpy(products[productCount-1].name, snacks[i]);
    }

    char *stationery[] = {
        "Ballpoint Pen", "Gel Pen", "Highlighter", "Spiral Notebook - 200 pages", "Sticky Notes",
        "A4 Paper - 1 page", "Sketchbook", "Pencil 2B", "Eraser", "Sharpener",
        "Paper Clips - 1 box", "Stapler & Staples", "Glue Stick", "Scissors", "Ruler",
        "Marker", "Scotch Tape", "Measurement Tape", "Color Paper", "Scientific Calculator"
    };
    int stationeryPrices[] = {5, 10, 25, 120, 45, 2, 150, 10, 10, 15, 50, 200, 50, 100, 20, 40, 40, 80, 3, 990};
    for(int i=0;i<20;i++) {
        products[productCount++] = (struct Product){id++, "", "Stationery", stationeryPrices[i]};
        strcpy(products[productCount-1].name, stationery[i]);
    }


    char *fruits[] = {
        "Apples - 1kg", "Banana - 1pc", "Orange - 1kg", "Tomatoes - 1kg", "Potatoes - 1kg",
        "Onion - 1kg", "Carrots - 1kg", "Mango - 1kg", "Jackfruit", "Lychee - 100pcs",
        "Guava - 1kg", "Pineapple - 1pc", "Watermelon", "Papaya - 1pc", "Pumpkin",
        "Dragon Fruit - 1kg", "Beans - 1kg", "Star Fruit - 1kg", "Radish - 1kg", "Lettuce - 100g"
    };
    int fruitPrices[] = {500, 12, 500, 180, 20, 80, 160, 80, 300, 350, 100, 70, 500, 80, 80, 200, 70, 80, 50, 85};
    for(int i=0;i<20;i++) {
        products[productCount++] = (struct Product){id++, "", "Fruits", fruitPrices[i]};
        strcpy(products[productCount-1].name, fruits[i]);
    }


    char *pharma[] = {
        "Ace 500mg", "Alcohol Pad", "Bextram Gold", "Ceevit", "Hexisol",
        "Histacin", "Lactogen", "Losectil", "Monas", "Napa 500mg",
        "Napa Syrup", "Nexum", "Norfloxillin", "Orsaline-N", "Parafol",
        "Rebufen", "Seclo", "Vital-D", "Ziflu", "Zimax"
    };
    int pharmaPrices[] = {12, 75, 360, 20, 55, 20, 675, 60, 175, 12, 35, 70, 430, 6, 35, 13, 60, 140, 15, 150};
    for(int i=0;i<20;i++) {
        products[productCount++] = (struct Product){id++, "", "Pharma", pharmaPrices[i]};
        strcpy(products[productCount-1].name, pharma[i]);
    }
}

void drawLine(int length) {
    for(int i=0;i<length;i++) printf("=");
    printf("\n");
}

void registerUser() {
    char username[50], password[50];
    printf("\n=== REGISTER ===\n");
    printf("Set Username: ");
    scanf("%s", username);
    printf("Set Password: ");
    scanf("%s", password);

    FILE *fp = fopen("users.txt", "w");
    if (fp != NULL) {
        fprintf(fp, "%s %s\n", username, password);
        fclose(fp);
        printf(" Registration successful!\n");
    } else {
        printf(" Error saving user data.\n");
    }
}

int login() {
    char inputUser[50], inputPass[50], fileUser[50], filePass[50];
    printf("\n=== LOGIN ===\n");
    printf("Username: ");
    scanf("%s", inputUser);
    printf("Password: ");
    scanf("%s", inputPass);

    FILE *fp = fopen("users.txt", "r");
    if (fp == NULL) {
        printf("No registered user found.\n");
        return 0;
    }

    fscanf(fp, "%s %s", fileUser, filePass);
    fclose(fp);

    return (strcmp(inputUser, fileUser) == 0 && strcmp(inputPass, filePass) == 0);
}

void showCategories() {
    drawLine(30);
    printf("Select a Category:\n");
    printf("1. Pantry\n2. Snacks\n3. Stationery\n4. Fruits\n5. Pharma\n");
    drawLine(30);
}

void showProductsByCategory(char category[]) {
    drawLine(60);
    printf("| %-4s | %-40s | %-10s |\n", "ID", "Item", "Price");
    drawLine(60);
    for(int i=0;i<productCount;i++) {
        if(strcmp(products[i].category, category)==0) {
            printf("| %-4d | %-40s | %-6d Tk |\n", products[i].id, products[i].name, products[i].price);
        }
    }
    drawLine(60);
}

struct Product getProductById(int id) {
    for(int i=0;i<productCount;i++) {
        if(products[i].id == id) return products[i];
    }
    struct Product p = {-1, "Not Found", "", 0};
    return p;
}

void addToCart(int id, int qty) {
    cart[cartCount++] = (struct CartItem){id, qty};
    printf("Added to cart!\n");
}

void checkout() {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    drawLine(40);
    printf("           PAYMENT RECEIPT\n");
    drawLine(40);
    printf("Date: %02d-%02d-%d Time: %02d:%02d\n",
           t->tm_mday, t->tm_mon+1, t->tm_year+1900, t->tm_hour, t->tm_min);
    drawLine(40);
    int total = 0;
    for(int i=0;i<cartCount;i++) {
        struct Product p = getProductById(cart[i].productId);
        int subTotal = p.price * cart[i].quantity;
        printf("%-25s x%d %6d Tk\n", p.name, cart[i].quantity, subTotal);
        total += subTotal;
    }
    drawLine(40);
    printf("TOTAL: %d Tk\n", total);
    drawLine(40);

    int paymentOption;
    printf("\nSelect Payment Method:\n");
    printf("1. Card\n2. Cash\n3. Bkash\n");
    printf("Enter option (1-3): ");
    scanf("%d", &paymentOption);

    switch(paymentOption) {
        case 1:
            printf("\nPayment Successful via Card.\n");
            break;
        case 2:
            printf("\nPayment Successful via Cash.\n");
            break;
        case 3:
            printf("\nPayment Successful via Bkash.\n");
            break;
        default:
            printf("\nInvalid payment option. Assuming Cash.\n");
            break;
    }

    printf("Thank you for shopping with us!\n");
    drawLine(40);
}

int main() {
    loadProducts();

    registerUser();
    if(!login()) {
        printf(" Login failed!\n");
        return 0;
    }
    printf("Login successful!\n");

    int categoryChoice, productId, qty, moreSame, moreCategory;
    while(1) {
        showCategories();
        printf("Enter category (0 to Checkout): ");
        scanf("%d", &categoryChoice);
        if(categoryChoice == 0) break;

        char *categoryName;
        switch(categoryChoice) {
            case 1: categoryName = "Pantry"; break;
            case 2: categoryName = "Snacks"; break;
            case 3: categoryName = "Stationery"; break;
            case 4: categoryName = "Fruits"; break;
            case 5: categoryName = "Pharma"; break;
            default: printf(" Invalid choice!\n"); continue;
        }

        do {
            showProductsByCategory(categoryName);
            printf("Enter Product ID: ");
            scanf("%d", &productId);
            printf("Enter Quantity: ");
            scanf("%d", &qty);
            addToCart(productId, qty);
            printf("Buy more from same category? (1=Yes, 0=No): ");
            scanf("%d", &moreSame);
        } while(moreSame);

        printf("Buy from another category? (1=Yes, 0=No): ");
        scanf("%d", &moreCategory);
        if(!moreCategory) break;
    }

    checkout();
    return 0;
}
