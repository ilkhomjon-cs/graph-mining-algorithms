CXX = g++
CXXFLAGS = -std=c++17 -g -O0 -Wall -Wextra \
	-fsanitize=address,undefined \
        -fno-omit-frame-pointer
LDFLAGS = -fsanitize=address,undefined

TARGET = graph
OBJDIR = object

OBJS = $(OBJDIR)/main.o $(OBJDIR)/graph.o $(OBJDIR)/utils.o $(OBJDIR)/maxclique_utils.o $(OBJDIR)/rmce.o

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET)

$(OBJDIR)/main.o: main.cpp utils.h rmce.h | $(OBJDIR) 
	$(CXX) $(CXXFLAGS) -c main.cpp -o $(OBJDIR)/main.o

$(OBJDIR)/graph.o: graph.cpp graph.h | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c graph.cpp -o $(OBJDIR)/graph.o

$(OBJDIR)/utils.o: utils.cpp utils.h | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c utils.cpp -o $(OBJDIR)/utils.o

$(OBJDIR)/maxclique_utils.o: maxclique_utils.cpp maxclique_utils.h utils.h graph.h | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c maxclique_utils.cpp -o $(OBJDIR)/maxclique_utils.o

$(OBJDIR)/rmce.o: rmce.cpp rmce.h maxclique_utils.h utils.h | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c rmce.cpp -o $(OBJDIR)/rmce.o

$(OBJDIR):
	mkdir -p $(OBJDIR)

clean:
	rm -rf $(OBJDIR) $(TARGET)
