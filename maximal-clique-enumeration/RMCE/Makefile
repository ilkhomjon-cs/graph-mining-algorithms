CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra

TARGET = graph
OBJDIR = object

OBJS = $(OBJDIR)/main.o $(OBJDIR)/graph.o $(OBJDIR)/graph_algo.o $(OBJDIR)/utils.o

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET)

$(OBJDIR)/main.o: main.cpp graph.h graph_algo.h utils.h | $(OBJDIR) 
	$(CXX) $(CXXFLAGS) -c main.cpp -o $(OBJDIR)/main.o

$(OBJDIR)/graph.o: graph.cpp graph.h | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c graph.cpp -o $(OBJDIR)/graph.o

$(OBJDIR)/graph_algo.o: graph_algo.cpp graph_algo.h graph.h | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c graph_algo.cpp -o $(OBJDIR)/graph_algo.o

$(OBJDIR)/utils.o: utils.cpp utils.h | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c utils.cpp -o $(OBJDIR)/utils.o

$(OBJDIR):
	mkdir -p $(OBJDIR)

clean:
	rm -rf $(OBJDIR) $(TARGET)
