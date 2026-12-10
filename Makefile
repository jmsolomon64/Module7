financial:
	g++ -o Financial ./FinancialData/main.cpp  -lssl -lcrypto
	./Financial -q USD -e EUR -b 100.10

financialClean:
	rm -f ./Financial

poke:
	g++ -o Poke ./Pokemon/main.cpp

pokeClean:
	rm -f ./Poke

clean:
	make financialClean
	make pokeClean