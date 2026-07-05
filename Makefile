CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g
TARGET   = bank
SRCDIR   = src
INCDIR   = include

SRCS = $(SRCDIR)/main.cpp \
       $(SRCDIR)/Account.cpp \
       $(SRCDIR)/SavingsAccount.cpp \
       $(SRCDIR)/CurrentAccount.cpp \
       $(SRCDIR)/Customer.cpp \
       $(SRCDIR)/Transaction.cpp \
       $(SRCDIR)/Bank.cpp

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -I$(INCDIR) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET) bank_data.txt

run: all
	./$(TARGET)
