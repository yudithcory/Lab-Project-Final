 #include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <windows.h>
#include <stdbool.h>
#include <ctype.h>
#include <conio.h>

#define MAXUSERS 100 //max 100 user dlm program ini
#define MAXLEADERBOARDUSERS 10 //max 10 user di leaderboard
#define DECKSIZE 52
#define HANDSIZE 5 //jlh kartu yg dimilki

typedef struct {
    int rank; // 1,2,3,4,5,6,7,8,9,10,11,12,13
    char suit, suitsymbol; // H,D,C,S
	char rankchar; // A,2,3,4,5,6,7,8,9,T,J,Q,K
} Card;

typedef struct{
    char name[21];
    int code; //ID user 4 digit
} User;

typedef struct{
    char name[21];
    int code, totalscore, highestscore;
    char lastplayeddate[15];
} PlayerScore;

User users[MAXUSERS]; //array simpan data 100 user yg terdaftar
PlayerScore highscores[MAXLEADERBOARDUSERS]; //array leaderboard/skor tertinggi (10)
int leaderboardcount = 0; //jlh user yg ada di leaderboard
int currentscore = 0, usercount = 0; 
char currentplayer[21] = ""; 

void mainmenu(), registration(), login(), exitgame(), enter(), header();
void gamemenu(const char *username), singleplayer(), playervsbot(), leaderboard(), searchuser(), howtoplay();
void loadscores(), savescore(int score), savetofile(), sortleaderboard(), sortcardsbyrank(Card cards[]), printcardart(Card hand[], int size, int shownumbers); 
void preparedeck(Card deck[]), shuffledeck(Card deck[]), dividecards(Card deck[], Card hand[], int *deckindex), rerollcards(Card deck[], Card hand[], int *deckindex, int *rerollcount); //bagikan 5 kartu ke player dan reroll jika mau
int evaluate5cardhand(Card hand[]);
bool isfullhouse(Card cards[]), isflush(Card cards[]), isstraight(Card cards[]), isthreeofakind(Card cards[]), istwopair(Card cards[]), ispair(Card cards[]); 
char getrankchar(int rank); //convert int rank 1-13 ke char
char getsuitsymbol(char suit); //convert HDCS ke simbol
Card createcard(int rank, char suit); //buat struct card

void enter(){
    printf("\nPress ENTER to continue... ");
    getchar(); } 

void header(){
    system("cls");
	printf("===============================================================================\n");
    printf("|                     F I V E   C A R D   P O C K E T                         |\n");
    printf("|             The Ultimate Poker-Inspired Card Game Challenge                 |\n");
    printf("===============================================================================\n\n"); }

void mainmenu(){
    int choice;
    char s[100];
    do { header();
    printf(" -------------------   W   E   L   C   O   M   E   !   ------------------------\n\n");
        printf("[1] Register\n");
        printf("[2] Login\n");
        printf("[3] Exit\n");
        printf("\nInput your choice: ");
        fgets(s, sizeof(s), stdin);
        if(sscanf(s, "%d", &choice) != 1 || choice < 1 || choice > 3){ //jika scanf tdk berhasil membaca tepat 1 angka misal: "hello", "123abc" atau yg di input selain 1-3
    	printf("\nInvalid choice! Please enter 1, 2, or 3.\n");
    	enter();
    	continue; }	
    	
    switch(choice){
        case 1: registration(); break;
        case 2: login(); break;
        case 3: exitgame(); break;
		} } while(choice != 3); } //loop trs selama input choice bukan 3 (exit) 
    
void gamemenu(const char *username){
    int choice;
	char s[100];
    strcpy(currentplayer, username); 
    do { header();
        printf("----- Welcome to FIVE CARD POCKET!\nYou logged in as: %s -----\n\n", username);
        printf("[1] Single Player Game Mode\n");
        printf("[2] Player vs Bot Game Mode\n");
        printf("[3] Leaderboard\n");
        printf("[4] Search user\n");
        printf("[5] How to Play\n");
        printf("[6] Logout\n");
        printf("\nInput your choice: ");
        fgets(s, sizeof(s), stdin);
        if(sscanf(s, "%d", &choice) != 1 || choice < 1 || choice > 6) {
	    printf("\nInvalid choice! Please enter 1, 2, 3, 4, 5, or 6.\n");
	    enter();
	    continue; }
    
    switch(choice) {
        case 1: singleplayer(); break;
        case 2: playervsbot(); break;
        case 3: leaderboard(); break;
        case 4: searchuser(); break;
        case 5: howtoplay(); break;
        case 6: printf("\nLogging out... Back to main menu\n");
            enter();
            return; //back ke mainmenu
        } } while(choice != 6); }

char getsuitsymbol(char suit){ 
    switch(suit){
        case 'H': return 'H'; //heart
        case 'D': return 'D'; //diamond
        case 'C': return 'C'; //club
        case 'S': return 'S'; //spade
        default: return ' '; } }

char getrankchar(int rank) {
    switch(rank) {
        case 1: return 'A'; //ace
        case 10: return 'T'; //10
        case 11: return 'J'; //jack
        case 12: return 'Q'; //queen
        case 13: return 'K'; //king
        default: if (rank >= 2 && rank <= 9) return '0' + rank; 
            return ' '; } }

Card createcard(int rank, char suit) { //buat kartu dgn rank dan suit tertentu. cth: createcard(1, 'H') -> Ace of Hearts
    Card card;
    card.rank = rank; //isi 1-13
    card.suit = suit; //isi HDCS nya
    card.rankchar = getrankchar(rank); //convert angka 1-13 ke character A-K (1 ke A, 11 ke J, dll)
    card.suitsymbol = getsuitsymbol(suit);
    return card; }

void preparedeck(Card deck[]) { // buat 1 set lengkap berisi 52 kartu scr urut, posisi 0-12 heart (AH, 2H, 3H, ..., KH), 13-25 diamond, 26-38 club, 39-51 spade
    char suits[] = {'H', 'D', 'C', 'S'};
    int index = 0;
    for(int j = 0; j < 4; j++) { //loop utk tiap HDCS
        for(int k = 1; k <= 13; k++) { //loop utk tiap 1-13
            deck[index] = createcard(k, suits[j]); //simpan card di deck
            index++; } } }

void shuffledeck(Card deck[]) {
    srand(time(NULL)); //tiap kali program jalan, hasil shuffle beda dan acak
    for(int i = DECKSIZE - 1; i > 0; i--) { //i dimulai dari 51 turun ke 1, pakai algoritma Fisher-Yates dari blkg ke dpn
        int j = rand() % (i + 1); //pilih random index dari 0 sampai i
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp; } }

void dividecards(Card deck[], Card hand[], int *deckindex) { //bagi 5 cards dari deck ke player
    for(int i = 0; i < 5 ; i++) {
        hand[i] = deck[*deckindex]; //ambil kartu dari deck
        (*deckindex)++; } }

void printcardart(Card hand[], int size, int shownumbers) { //bikin tampilan kartunya
    if(shownumbers){ //nampilin nomor kartu misal [1][2][3][4][5]
        for(int i = 0; i <5; i++) printf("    [%d]    ", i+1); 
        } printf("\n");
	
    for(int i = 0; i < 5; i++) printf("  +-----+  "); //top border
    printf("\n");
    
    for(int i = 0; i < 5; i++){ //rank (top left corner)
        if(hand[i].rank == 10) printf("  |10   |  "); //khusus angka 10 (2 digit)
        else printf("  |%c    |  ", hand[i].rankchar);  // 'A','2', ...,'T','K'
    } printf("\n"); 
    
    for(int i = 0; i < 5; i++) printf("  |  %c  |  ", hand[i].suitsymbol); //suit symbol (middle)
    printf("\n");
    
    for(int i = 0; i < 5; i++) { //rank (bottom right corner)
        if(hand[i].rank == 10) printf("  |   10|  ");
        else printf("  |    %c|  ", hand[i].rankchar); 
    } printf("\n");
    
    for(int i = 0; i < 5; i++) printf("  +-----+  "); //bottom border
    printf("\n"); }

void rerollcards(Card deck[], Card hand[], int *deckindex, int *rerollcount){
	char choice;
    system ("cls");
    printf("=== REROLL CARDS ===\n\n");
    printf("Your current cards:\n"); //kartu stlh di reroll
    printcardart(hand, HANDSIZE, 1); 
    printf("\nDo you want to reroll ALL cards? (y/n): ");
    scanf(" %c", &choice);
    while(getchar() != '\n');
    
    if(choice == 'y' || choice == 'Y') { 
        if(*rerollcount >= 2) { //cek apa msh ada reroll tersisa
            printf("\nYou've used all your rerolls!\n");
            enter();
            return; }
	    dividecards(deck, hand, deckindex); //ganti 5 kartu dgn yg baru
		(*rerollcount)++;
	
        printf("\n----------------------------------------------\n");
        printf("           CARDS HAVE BEEN REROLLED!\n");
        printf("----------------------------------------------\n\n");
        printf("Your new cards:\n");
        printcardart(hand, HANDSIZE, 1);
        printf("Rerolls used: %d/2\n", *rerollcount);
        enter();}
        
    else if (choice == 'n' || choice == 'N'){ //jika no
		printf("\nKeeping your current cards.\n");
        enter(); }
    else {
        printf("\nInvalid choice! Please enter 'y' or 'n'.\n");
        enter(); } } 

void sortcardsbyrank(Card cards[]) { //bubble sort
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4 - i; j++) { 
            if(cards[j].rank > cards[j+1].rank) { //jika kartu posisi j > kartu j+1, swap
                Card temp = cards[j];
                cards[j] = cards[j+1];
                cards[j+1] = temp;
            } } } }

bool isfullhouse(Card cards[]){
    int rankcount[14] = {0};
    for(int i = 0; i < HANDSIZE; i++) rankcount[cards[i].rank]++;
    int hasThree = 0, hasTwo = 0;
    for(int j = 1; j <= 13; j++) {
        if(rankcount[j] == 3) hasThree = 1;
        if(rankcount[j] == 2) hasTwo = 1; }
    return (hasThree && hasTwo);
}

bool isflush(Card cards[]) {
    char firstsuit = cards[0].suit;
    for(int i = 1; i < HANDSIZE; i++) if(cards[i].suit != firstsuit) return false; 
    return true; }

bool isstraight(Card cards[]) {
    Card temp[HANDSIZE];
    for(int i = 0; i < HANDSIZE; i++) temp[i] = cards[i];
    sortcardsbyrank(temp);
    if(temp[0].rank == 1 && temp[1].rank == 2 && temp[2].rank == 3 && temp[3].rank == 4 && temp[4].rank == 5) return true; // Check for A-2-3-4-5 straight
    for(int i = 1; i < HANDSIZE; i++) if(temp[i].rank != temp[i-1].rank + 1) return false;
    return true; }

bool isthreeofakind(Card cards[]){
    int rankcount[14] = {0};
    for(int i = 0; i < HANDSIZE; i++) rankcount[cards[i].rank]++;
    for(int j = 1; j <= 13; j++) if(rankcount[j] >= 3) return true;
    return false; }

bool istwopair(Card cards[]) {
    int rankcount[14] = {0};
    for(int i = 0; i < HANDSIZE; i++) rankcount[cards[i].rank]++;
    int pairCount = 0;
    for(int j = 1; j <= 13; j++) if(rankcount[j] == 2) pairCount++;
    return (pairCount == 2); }

bool ispair(Card cards[]) {
    int rankcount[14] = {0};
    for(int i = 0; i < HANDSIZE; i++) rankcount[cards[i].rank]++;
    for(int j = 1; j <= 13; j++) if(rankcount[j] == 2) return true;
    return false; }

int evaluate5cardhand(Card hand[]){ //nilai kartunya berupa points
    printf("\nYour 5-card hand: ");
    for(int i = 0; i < HANDSIZE; i++) {
        if(hand[i].rank == 10) printf("10%c ", hand[i].suitsymbol);
        else printf("%c%c ", hand[i].rankchar, hand[i].suitsymbol);}
    	printf("\n");
    
    int rankcount[14] = {0};
    for(int i = 0; i < HANDSIZE; i++) rankcount[hand[i].rank]++;
    
    bool flush = isflush(hand);
    bool straight = isstraight(hand);
    
    if(isfullhouse(hand)) {
        printf("FULL HOUSE!\n"); return 200; }
    if(flush) {
        printf("FLUSH! (5 cards same suit)\n"); return 150; }
    if(straight) {
        printf("STRAIGHT! (5 consecutive cards)\n"); return 100; }
    if(isthreeofakind(hand)) {
    	printf("THREE OF A KIND!\n"); return 60; }
    if(istwopair(hand)) {
        printf("TWO PAIR!\n"); return 40; }
    if(ispair(hand)) {
        printf("ONE PAIR!\n"); return 20; }
    
    int high = 0, highIndex = 0;
    for(int i = 0; i < HANDSIZE; i++) {
        if(hand[i].rank == 1) { // Ace
            printf("Hand: HIGH CARD! (Ace)\n"); return 10; }
        if(hand[i].rank > high) {
        	high = hand[i].rank;
            highIndex = i; }
    } printf("Hand: HIGH CARD! (%c%c)\n", hand[highIndex].rankchar, hand[highIndex].suitsymbol);
    return 10; }

void playervsbot() {
    system("cls");
    printf(" +----------------------------------------------------------+\n");
    printf(" |                  PLAYER vs BOT MODE                      |\n");
    printf(" |                  (Best of 3 Rounds)                      |\n");
    printf(" +----------------------------------------------------------+\n");
    printf(" Player: %s\n", currentplayer);
    printf(" Opponent: Computer Bot\n\n");
    
    int playerwins = 0, botwins = 0, lastPlayerScore = 0;
    int round = 1;
    
    while(playerwins < 2 && botwins < 2) {
        printf("\n ==================================================\n");
        printf(" =                 ROUND %d                        =\n", round);
        printf(" ==================================================\n\n");
        printf("Current Score: %s %d - %d Bot\n", currentplayer, playerwins, botwins);
        printf("Press ENTER to start round...");
        getchar();
        
        Card deck[DECKSIZE];
        preparedeck(deck), shuffledeck(deck);
        Card playerhand[HANDSIZE], bothand[HANDSIZE];
        int deckindex = 0, playerreroll = 0, playerrerolldone = 0;
        dividecards(deck, playerhand, &deckindex), dividecards(deck, bothand, &deckindex);
        
        while(playerreroll < 2 && !playerrerolldone) {
            system("cls");
            printf(" +----------------------------------------------------------+\n");
            printf(" |                  PLAYER vs BOT MODE                      |\n");
            printf(" +----------------------------------------------------------+\n\n");
            printf("\n--- YOUR TURN ---\n");
            printf("YOUR CARDS: \n");
            printcardart(playerhand, HANDSIZE, 1);
            printf("Rerolls remaining: %d/2\n", 2 - playerreroll);
            printf("[1] Reroll ALL cards\n");
            printf("[2] Keep cards\n");
            printf("\nYour choice: ");
            int choice;
            scanf("%d", &choice);
            while(getchar() != '\n'); 
            
            if(choice == 1) {
                dividecards(deck, playerhand, &deckindex);
                playerreroll++;
                printf("\nCards have been rerolled! Rerolls used: %d/2\n", playerreroll);
                enter();
            } else if(choice == 2) playerrerolldone = 1;
            else {
                printf("Invalid choice! Please choose 1 or 2.\n");
                enter(); }}
        
        system("cls");
        printf("+----------------------------------------------------------+\n");
        printf("|                  PLAYER vs BOT MODE                      |\n");
        printf("+----------------------------------------------------------+\n\n");
        printf("\n--- BOT'S TURN ---\n");
        printf("Bot is thinking...\n");
        Sleep(6000);
        
        int botreroll = 0;
        int botscore = evaluate5cardhand(bothand);
        
        if(botreroll < 2 && botscore < 80 && (rand() % 100) < 60) {
            dividecards(deck, bothand, &deckindex);
            botreroll++;
            printf("Bot decided to reroll! (Used: %d/2)\n", botreroll);
        } else printf("Bot decided to keep his cards.\n");
        Sleep(6000);
        
        system("cls");
        printf("----------------------------------------------\n");
        printf("                 FINAL RESULT                 \n");
        printf("----------------------------------------------\n\n");
        printf("Your hand:\n");
        printcardart(playerhand, HANDSIZE, 1);
        int playerScore = evaluate5cardhand(playerhand); 
        lastPlayerScore = playerScore;
        printf("Your score: %d points\n\n", playerScore);
        printf("Bot's hand:\n");
        printcardart(bothand, HANDSIZE, 1);
        botscore = evaluate5cardhand(bothand);
        printf("Bot's score: %d points\n\n", botscore);
        
        printf("----------------------------------------------\n");
        if(playerScore > botscore) {
            printf("?? YOU WIN ROUND %d! ??\n", round);
            playerwins++;
        } else if(botscore > playerScore) {
            printf("?? BOT WINS ROUND %d! ??\n", round);
            botwins++;
        } else printf("?? ROUND %d IS A DRAW! ??\n", round);
        printf("----------------------------------------------\n\n");
        printf("MATCH SCORE: %s %d - %d Bot\n\n", currentplayer, playerwins, botwins);
        round++;
        printf("Press ENTER to continue to next round...");
        getchar(); }
    
    system("cls");
    printf("+----------------------------------------------------------+\n");
    printf("|                  MATCH FINISHED!                         |\n");
    printf("+----------------------------------------------------------+\n\n");
    printf("FINAL SCORE: %s %d - %d Bot\n\n", currentplayer, playerwins, botwins);
    if(playerwins == 2) {
        printf("==============================================\n");
        printf("          ?? VICTORY! YOU WIN! ??              \n");
        printf("==============================================\n\n");
        
        printf("Your final round score: %d points\n", lastPlayerScore);
        savescore(lastPlayerScore);
        printf("Score saved to leaderboard!\n");
        
        if(botwins == 0) printf("Dominant victory! (2-0)\n");
        else printf("Close win! (2-1)\n");
        } else {
        printf("==============================================\n");
        printf("           ?? DEFEAT! BOT WINS! ??            \n");
        printf("==============================================\n\n");
        
        if(playerwins == 0) printf("Tough loss... (0-2)\n");
    	else printf("Close loss... (1-2)\n");
        printf("Better luck next time!\n");
    } printf("\nPress ENTER to return to menu...");
    getchar(); }

void singleplayer() {
    system ("cls");
    printf(" +----------------------------------------------------------+\n");
    printf(" |                 SINGLE PLAYER MODE                       |\n");
    printf(" +----------------------------------------------------------+\n\n");
    printf("Player: %s\n\n", currentplayer);
    printf("Shuffling deck...\n"); Sleep(2000);
    
    Card deck[DECKSIZE];
    preparedeck(deck), shuffledeck(deck);
    Card hand[HANDSIZE];
    int deckindex = 0, rerollcount = 0, rerolldone = 0;
    dividecards(deck, hand, &deckindex);
    
    while(rerollcount < 2 && !rerolldone) {
        system("cls");
        printf("\n|             ---    YOUR 5 CARDS    ---               |\n\n");
        printcardart(hand, HANDSIZE, 1);
        printf("Rerolls remaining: %d/2\n", 2 - rerollcount);
        printf("[1] Reroll ALL cards\n");
        printf("[2] Keep cards\n");
        printf("\nYour choice: ");
        
        int choice;
        scanf("%d", &choice); 
        while(getchar() != '\n');
        if(choice == 1){
            dividecards(deck, hand, &deckindex);
            rerollcount++;
            printf("\nCards have been rerolled! Rerolls used: %d/2\n", rerollcount);
            enter();
        } else if(choice == 2) rerolldone = 1;
        else {
            printf("Invalid choice! Please choose 1 or 2.\n");
            enter();}}
    
    system("cls");
    printf("\n            ---   FINAL SCORE   ---            \n\n"); 
    printf("Your final cards:\n");
    printcardart(hand, HANDSIZE, 1);
    
    int score = evaluate5cardhand(hand);
    printf("\n+-------------------------------------+\n");
    printf("| Player: %-25s   |\n", currentplayer);
    printf("| Score : %-5d                       |\n", score);
    printf("+-------------------------------------+\n\n");
    savescore(score);
    printf("\nScore saved to leaderboard!\n");
    enter();
}

void sortleaderboard(){
    for(int i = 0; i < leaderboardcount - 1; i++){
        for(int j = 0; j < leaderboardcount - i - 1; j++){ //buat bandingin elemen berdekatan
            if(highscores[j].totalscore < highscores[j+1].totalscore){ //cek apa skor total player di posisi j < player di posisi j+1, kalo iya swap
                PlayerScore temp = highscores[j];
                highscores[j] = highscores[j+1];
                highscores[j+1] = temp; } } } }

void savetofile() { //save ke file scores.txt
    FILE *fp = fopen("scores.txt", "w"); //buka dan write file scores.txt
    for(int i = 0; i < leaderboardcount; i++) fprintf(fp, "%s|%d|%s\n", highscores[i].name, highscores[i].totalscore, highscores[i].lastplayeddate); //tulis data player ke file dgn format berikut
    fclose(fp); }

void loadscores() {  //nampilin scores dari file
    FILE *fp = fopen("scores.txt", "r"); //buka dan read file scores.txt
    leaderboardcount = 0; //reset ke 0
    while(fscanf(fp, "%19[^|]|%d|%19[^\n]\n", highscores[leaderboardcount].name, &highscores[leaderboardcount].totalscore, highscores[leaderboardcount].lastplayeddate) == 3) {
        leaderboardcount++;
        if(leaderboardcount >= MAXLEADERBOARDUSERS) break; //kalau udh 10 stop
		} fclose(fp); }
	
void savescore(int score) { //save score ke file & memory
    char date[20];
    int day, month, year;
    while(1) {
        printf("Enter today's date (DD/MM/YYYY): ");
        scanf("%19[^\n]", date);
        getchar();
    if(sscanf(date, "%d/%d/%d", &day, &month, &year) != 3) {
	printf("\n[ERROR] Use DD/MM/YYYY format!\n\n"); continue; }
    if(day < 1 || day > 31 || month < 1 || month > 12 || year < 2000 || year > 2030) {
        printf("\n[ERROR] Invalid date!\n\n"); 
		continue; } 
		break; }
    
    for(int i = 0; i < leaderboardcount; i++){ //cari apa player udh ada di leaderboard
        if(strcmp(highscores[i].name, currentplayer) == 0) { //bandingkan nama player di leaderboard dgn currentplayer, jika sama
            highscores[i].totalscore += score; //tambah skor ke totalscore
            strcpy(highscores[i].lastplayeddate, date); //update tgl terakhir main
            sortleaderboard(); savetofile();
            return; } }
    if(leaderboardcount < MAXLEADERBOARDUSERS){ //blm ada data samsek
        strcpy(highscores[leaderboardcount].name, currentplayer); //copy nama player ke array leaderboard
        highscores[leaderboardcount].totalscore = score;
        strcpy(highscores[leaderboardcount].lastplayeddate, date); //set tgl main pertama kali
        leaderboardcount++;
        sortleaderboard(); savetofile(); } }

void leaderboard(){
    system("cls");
    printf(" +-----------------------------------------------------------+\n");
    printf(" |             LEADERBOARD FIVECARD POCKET                   |\n");
    printf(" +-----------------------------------------------------------+\n\n");
    printf("• Shows TOP 10 players\n");
    printf("• Ranked by TOTAL SCORE (highest first)\n");
    printf("• Single Player mode scores only\n");
    printf("• Updated after every Single Player game\n\n");
    
    printf("Current Leaderboard Status: \n");
    loadscores(); //load data dari file

    if(leaderboardcount == 0) { 
        printf("+-------------------------------------+\n");
        printf("|            No scores yet!           |\n");
        printf("|        Be the first to play!        |\n");
        printf("+-------------------------------------+\n");}
    else { 
		printf("Current TOP %d Players:\n\n", (leaderboardcount > 10) ? 10 : leaderboardcount);
        printf("+------+--------------------+-------------+-------------------+\n");
        printf("| Rank | Player Name        | Total Score | Last Played Date  |\n");
        printf("+------+--------------------+-------------+-------------------+\n");
        
        int displaycount = (leaderboardcount > 10) ? 10 : leaderboardcount;
        for(int i = 0; i < displaycount; i++) {
        printf("| %4d | %-18s | %10d  | %-15s  |\n", i + 1, highscores[i].name, highscores[i].totalscore, highscores[i].lastplayeddate);}
        printf("+------+--------------------+-------------+-------------------+\n\n");
        
        if(strlen(currentplayer) > 0){ 
		int found = 0, userrank = 0;
        for(int i = 0; i < leaderboardcount; i++) {
            if(strcmp(highscores[i].name, currentplayer) == 0) {
                userrank = i + 1;
                found = 1;
                printf("YOUR POSITION:\n");
                printf("• Rank: #%d out of %d players\n", userrank, leaderboardcount);
                printf("• Total Score: %d points\n", highscores[i].totalscore);
                printf("• Last Played: %s\n", highscores[i].lastplayeddate);
                break; }}
		printf("\nLEADERBOARD STATISTICS:\n");
        printf("• Total Players: %d\n", leaderboardcount);
        printf("• Top Score: %d\n", highscores[0].totalscore);
}     enter(); } }

void searchuser() {
    int choice, searchcode, found = 0;
    char searchstr[100];   
    do {
        system("cls");
        printf(" +----------------------------------------------------------+\n");
        printf(" |                     SEARCH USER                          |\n");
        printf(" +----------------------------------------------------------+\n\n");
        printf("Search Options:\n");
        printf("[1] Search by Name\n");
        printf("[2] Check Your Rank in Leaderboard\n");
        printf("[3] Back\n");
        printf("\nYour choice: ");
        scanf("%d", &choice);
        while(getchar() != '\n');
        switch(choice) {
            case 1:
                system("cls");
                printf(" +----------------------------------------------------------+\n");
                printf(" |                  SEARCH BY NAME                         |\n");
                printf(" +----------------------------------------------------------+\n\n");
                printf("Enter name to search: ");
                fgets(searchstr, sizeof(searchstr), stdin);
                searchstr[strcspn(searchstr, "\n")] = '\0';
                found = 0;
                printf("\n+------+--------------------+------------+\n");
                printf("| No.  | Name               | Code       |\n");
                printf("+------+--------------------+------------+\n");
                for(int i = 0; i < usercount; i++) {
                    if(strstr(users[i].name, searchstr) != NULL){
                        found++;
                        printf("| %4d | %-18s | %10d |\n", found, users[i].name, users[i].code); } }
                if(found == 0) printf("|            NO USER FOUND!              |\n");
                printf("+------+--------------------+------------+\n");
                printf("\nTotal found: %d user(s)\n", found);
                enter();
                break;
                
            case 2:
                system("cls");
                printf(" +----------------------------------------------------------+\n");
                printf(" |               YOUR LEADERBOARD RANK                     |\n");
                printf(" +----------------------------------------------------------+\n\n");
                if(strlen(currentplayer) == 0) {
                    printf("You are not logged in!\n");
                    enter();
                    break; }
                loadscores(); // Load leaderboard data
                int yourRank = -1, yourScore = 0;
                char yourDate[15] = "";
                
                for(int i = 0; i < leaderboardcount; i++) {
                    if(strcmp(highscores[i].name, currentplayer) == 0) {
                        yourRank = i + 1;  // Rank starts from 1
                        yourScore = highscores[i].totalscore;
                        strcpy(yourDate, highscores[i].lastplayeddate);
                        break; } }
                if(yourRank != -1) {
                    printf("Player: %s\n", currentplayer);
                    printf("Rank  : #%d out of %d players\n", yourRank, leaderboardcount);
                    printf("Score : %d points\n", yourScore);
                    int start = (yourRank > 3) ? yourRank - 3 : 1;
                    int end = (yourRank + 2 <= leaderboardcount) ? yourRank + 2 : leaderboardcount;
 }
					else printf("You are not on the leaderboard yet!\nPlay Single Player mode to get on the leaderboard.\n");
                enter();
                break;
                
            case 3: return;
                
            default: printf("\nInvalid choice! Please enter 1, 2, or 3.\n");
                enter();}
    } while(choice != 3);}

void howtoplay(){
    int page = 1;
    char choice;
    do { system("cls");
        printf("+=========================================================+\n");
        printf("|                FIVE CARD POCKET TUTORIAL                |\n");
        printf("|                     Page %d of 4                         |\n", page);
        printf("+=========================================================+\n\n");
        
        switch(page) {
            case 1:
                printf("*                 GAME MODES OVERVIEW                     *\n\n");
                printf("  +-----------------------------------------+\n");
                printf("  * 1. SINGLE PLAYER MODE                   *\n");
                printf("  *    • Play solo, aim for high scores     *\n");
                printf("  *    • Scores saved to Leaderboard        *\n");
                printf("  *    • Compete for top rankings           *\n");
                printf("  +-----------------------------------------+\n");
                printf("  * 2. PLAYER vs BOT MODE                   *\n");
                printf("  *    • Play against AI opponent           *\n");
                printf("  *    • First to win 2 rounds wins match   *\n");
                printf("  *    • Head-to-head competition           *\n");
                printf("  +-----------------------------------------+\n\n");
                printf(" ? COMMON GAMEPLAY (Both Modes):\n");
                printf("  1. Get 5 random cards\n");
                printf("  2. Choose which cards to replace/reroll (0-5 cards) OPTIONAL, max 2 times\n");
                printf("  3. Get new cards for discarded ones\n");
                printf("  4. Form best 5 card poker hand\n");
                printf("  5. Get score/result based on hand\n\n");
                
                printf(" ? CARD:\n");
                printf("  2-10 = Face value\n");
                printf("  Ace (A) = 1 | Jack (J) = 11 | Queen (Q) = 12 | King (K) = 13\n\n");
                printf(" ? SUITS:\n");
                printf("  ? Hearts | ? Diamonds | ? Clubs | ? Spades\n\n"); 
                break;
                
            case 2:
                printf("*               SINGLE PLAYER MODE DETAILS                *\n\n");
                printf(" ? HOW SINGLE PLAYER WORKS:\n");
                printf("  +-----------------------------------------------------------+\n");
                printf("  * • Play by yourself, no opponent                          *\n");
                printf("  * • Goal: Get highest possible score                        *\n");
                printf("  * • Score based on hand ranking and added to TOTAL SCORE    *\n");
                printf("  +-----------------------------------------------------------+\n\n");
                printf(" ? SCORING SYSTEM (Single Player):\n");
                printf("  +---------------------------------------------------------------------------------+\n");
                printf("  *   HAND                    *  POINTS  *  EXAMPLE                                 *\n");
                printf("  +---------------------------+-----------+-----------------------------------------+\n");
                printf("  * FULL HOUSE (3+2 same)     *   200    *  8? 8? 8? Q? Q? Three + Pair             *\n");
                printf("  * FLUSH (5 same suit)       *   150    *  ?A ?10 ?7 ?5 ?3 Same suit, any ranks    *\n");
                printf("  * STRAIGHT (5 in row)       *   100    *  10? 9? 8? 7? 6? Consecutive numbers     *\n");
                printf("  * THREE OF A KIND (3 same)  *    60    *  Q? Q? Q? 9? 4? Three cards same rank    *\n");
                printf("  * TWO PAIR (2+2 same)       *    40    *  K? K? 9? 9? 5? Two different pairs      *\n");
                printf("  * ONE PAIR (2 same)         *    20    *  A? A? J? 8? 3? Two cards same rank      *\n");
                printf("  * HIGH CARD (Highest Card)  *    10    *  K? Q? J? 9? 4? Highest single card      *\n");
                printf("  +---------------------------------------------------------------------------------+\n\n");
                break; 
                
            case 3:
                printf("*              PLAYER vs BOT MODE DETAILS                 *\n\n");
                printf(" ? HOW PLAYER vs BOT WORKS:\n");
                printf("  +-----------------------------------------------------+\n");
                printf("  * • Play against AI (Computer Bot) opponent          *\n");
                printf("  * • Best of 3 rounds (first to win 2 rounds)         *\n");
                printf("  * • Both get 5 cards, can replace/reroll            *\n");
                printf("  * • Compare hands each round                        *\n");
                printf("  * • Win round = + 1 point                           *\n");
                printf("  * • Win match = V I C T O R Y                       *\n");
                printf("  +-----------------------------------------------------+\n\n");
                printf(" ? WINNING CONDITIONS:\n");
                printf("  +----------+------------------------+\n");
                printf("  *  SCORE   *       DESCRIPTION      *\n");
                printf("  *----------+------------------------*\n");
                printf("  *   2-0    * Dominant victory!      *\n");
                printf("  *   2-1    * Close win!             *\n");
                printf("  *   1-2    * Close loss             *\n");
                printf("  *   0-2    * Tough loss             *\n");
                printf("  +----------+------------------------+\n\n");
                break;
                
            case 4:
                printf("*               TIPS & SCORING SYSTEM                     *\n\n");
                printf(" ? STRATEGY TIPS:\n");
                printf("  1. In Single Player: aim for highest score\n");
                printf("  2. In vs Bot: focus on beating opponent's hand\n");
                printf("  3. Keep pairs and potential flushes/straights\n");
                printf("  4. Discard cards that don't help combinations\n\n");
                printf("  REROLL WISELY:\n");
                printf("     • Use rerolls when you have no good combinations\n");
                printf("  HAND PRIORITY:\n");
                printf("     • Always aim for Fullhouse, Flush or Straight cards first\n");
                printf("     • Three of a Kind is rare but valuable\n");
                printf("     • One Pair and Two Pair is better than just High Card\n\n\n");
                printf("+----------------------------------------------------+\n");
                printf("*             Practice makes perfect!                *\n");
                printf("*   The more you play, the better you'll get!        *\n");
                printf("+----------------------------------------------------+\n");	
                break;}
        
        printf("| [N] Next Page | [P] Previous Page | [Q] Quit Tutorial |\n");
        printf("Your choice (capital/noncapital letter): ");
        scanf(" %c", &choice);
        while(getchar() != '\n');
        switch(toupper(choice)) {
            case 'N': if(page < 4) page++; break;
            case 'P': if(page > 1) page--; break;
            case 'Q': return;
            default: printf("\nInvalid choice! Please enter N, P or Q! "); enter();}
    } while(1); }
    
void registration(){
    char name[100];
    int code;
    system("cls");
    printf("+----------------------------------------------------------+\n");
    printf("|                     REGISTER PAGE                        |\n");
    printf("+----------------------------------------------------------+\n\n");

    while(1) {
        printf("Input your name (Max 20 characters of Alphabets, Numbers or Symbols combined): ");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = '\0';
        if(strlen(name) > 20){
            printf("\n[ERROR] Name must be max 20 characters!\n\n");
            continue; }
        
        int taken = 0;
        for(int i = 0; i < usercount; i++){
            if(strcmp(users[i].name, name) == 0){
                taken = 1;
                break; } }
        if(taken){
            printf("\n[ERROR] Name '%s' is already taken!\n\n", name);
            continue;
        } break; }

    while(1) {
        printf("Choose 4 digit code (1000-9999): ");
        if(scanf("%d", &code) != 1) {
            printf("\n[ERROR] Must be numbers only!\n\n");
            while(getchar() != '\n');
            continue;
        } while(getchar() != '\n');
        if(code < 1000 || code > 9999){
            printf("\n[ERROR] Must be exactly 4 digits (1000-9999)!\n\n");
            continue; }
        
        int taken = 0;
        for(int i = 0; i < usercount; i++) {
        if(users[i].code == code) {
            taken = 1;
            break; } }
        if(taken){
            printf("\n[ERROR] Code %d is already used!\n\n", code);
            continue;
        } break; }

    if(usercount < MAXUSERS) {
        strcpy(users[usercount].name, name);
        users[usercount].code = code;
        usercount++;
        printf("\n");
        printf("+---------------------------------------+\n");
        printf("|        REGISTRATION SUCCESSFUL!       |\n");
        printf("+---------------------------------------+\n");
        printf("| Name: %-25s       |\n", name);
        printf("| Code: %04d                            |\n", code);
        printf("+---------------------------------------+\n");
        printf("\nYou can now login with this username and code.\n");
    } else printf("\n[ERROR] Maximum number of users reached!\n");
    enter(); }

void login(){
    char name[100];
    int code;
    int found;
    system ("cls");
    printf(" +----------------------------------------------------------+\n");
    printf(" |                       LOGIN PAGE                         |\n"); 
    printf(" +----------------------------------------------------------+\n\n");
    if(usercount == 0){ //cek ada user terdaftar/tidak
        printf("No registered users found! Please register first.\n");
        enter();
        return; }
        
    printf("Input your username: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';
        
	while(1){
    	printf("Input your 4 digit ID code: "); 
        if(scanf("%d", &code) != 1) {
            printf("\n[ERROR] Invalid code! Must be numbers only.\n\n");
            while(getchar() != '\n');
            continue; } 
		while(getchar() != '\n');
			
        if(code >= 1000 && code <= 9999) break; 
        else printf("\n[ERROR] Code must be 4 digits (1000-9999)!\n\n"); }
                
        found = 0;
        for(int i = 0; i < usercount; i++) {
            if(strcmp(users[i].name, name) == 0 && users[i].code == code) {
                found = 1;
                break; } }            
        if (found){
            printf(" \n\n +-------------------------------------+\n");
            printf(" |        LOGIN SUCCESSFUL!            |\n");
            printf(" +-------------------------------------+\n\n");
            printf("Welcome back, %-25s \n", name);
            enter();
            gamemenu(name); }
    else {
	printf("\n[ERROR] Invalid username or code!\n");
    enter();
    return; } }

void exitgame(){         
    system ("cls");
    printf("================================================================\n");
    printf("|                     G O O D B Y E !                          |\n");
    printf("|            Thanks for playing FIVE CARD POCKET!              |\n");
    printf("================================================================\n\n");
    Sleep(2000); 
	exit(0); }

int main(){
    usercount = 0, currentscore = 0, leaderboardcount = 0; //utk reset semuanya ke 0 
	strcpy(currentplayer, ""); //string kosong, tdk ada user yg lg login
    mainmenu();
    return 0; }
    
    
