Eugene's Burgers Food Snacks Ordering System

This is a food snacks and drink ordering program I made in C for school. You pick what you want to eat,
choose a size, pay (or choose cash on delivery), and the program prints a receipt and saves it to a file.

What it can do

Order food, then add drinks if you want
Choose sizes for some items, like Medium, Large, or Family for pizza and fries
Pay with Cash on Delivery, GCash, or PayMaya
For GCash and PayMaya, enter your mobile number and an OTP (you get 3 tries)
See a receipt with the date, your orders, the total, and the payment status
Check your past orders anytime from the main menu
Files

eugenemain.c - the main program and the menu
order.h - the menu, taking orders, and the input helpers
payment.h - everything about payment and the OTP
receipt.h - printing the receipt, saving it, and viewing order history
How to run it
Put all 4 files in the same folder, then compile Eugenegwapo.c:

gcc eugenemain.c -o order
./order
If you're on Windows, run order.exe instead.

How to use it

Type 1 to start a new order.
Pick an item, choose a size if it has one, then type how many you want. Type 0 when you're done.
The program asks if you want to add drinks. Type yes or no.
Choose how you want to pay. For GCash or PayMaya, type an 11-digit number that starts with 09, then type the OTP shown on the screen.
Your receipt shows up and gets saved in Receipts.txt.
To see your old orders, type 2 in the main menu.
Good to know

The GCash and PayMaya payments are only a simulation, so no real money is used. The OTP is shown on the screen instead of being sent to a phone.
Compose
Write to Eugene Clarito
