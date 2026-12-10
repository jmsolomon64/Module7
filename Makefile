financial:
	g++ -o Financial ./FinancialData/main.cpp  -lssl -lcrypto
	./Financial -q USD -e EUR -b 100.10

financialClean:
	rm -f ./Financial

statistics:
	g++ -o Statistics ./Generics/minMaxMed.cpp
	./Statistics

statisticsClean:
	rm -f ./Statistics 

poke:
	g++ -o Poke ./Pokemon/main.cpp

pokeClean:
	rm -f ./Poke

clean:
	make financialClean
	make statisticsClean
	make pokeClean