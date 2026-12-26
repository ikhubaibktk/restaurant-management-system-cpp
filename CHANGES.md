# Changes

## Bugs fixed
| Problem | Fix |
|---|---|
| Typing a letter at a prompt exited the program or looped forever | All input goes through utils/Input.h, which re-asks |
| Items after the 20th in a cart were dropped from the bill | Cart capped at the order's limit (20) |
| With the kitchen queue full (50), an order was accepted but never cooked | Submit is refused and the cart is kept |
| With the priority queue full, a moved order was lost | Checked before removing it from the FIFO queue |
| With 100 transactions, payment removed the order without recording it | Payment is refused |
| An order could be marked READY (and paid) without being cooked | Only COOKING orders can be marked READY |
| Priority and prep time were not copied to the active order | Both records are updated |
| "Now Cooking" showed status PENDING | Shows the updated order |
| A second order on a table could block payment of a ready one | Oldest READY order for the table is billed |
| Price range skipped items equal to the max price | Right subtree is searched when price <= max |
| Removing a missing menu item or recipe step reported success | Reports not found |
| Large amounts printed as 1.23457e+06 | Printed in full |
| Table status was not linked to orders or payments | Shared TableStatus; table with unpaid orders cannot be freed |
| Any text was accepted as payment method | Cash or Card only, 0 cancels |

## Improvements
- Real date and time instead of a fixed string.
- Menu option to mark an item available / unavailable.
- Duplicate menu names rejected; recipe lookup ignores letter case.
- Table numbers limited to 1-10.
- Destructors added for the BST and linked lists.

## Not changed
- models/Recipe.h, utils/FileHandler.h, isValidChoice() and PaymentSystem::run() are unused.
- Data is not saved between runs.
- Report, demo guide and slides were not edited.

## Build
    g++ -std=c++11 main.cpp -o main
