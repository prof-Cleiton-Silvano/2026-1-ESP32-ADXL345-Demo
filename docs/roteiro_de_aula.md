# Roteiro de aula pratica

## Proposta

Usar o ESP32-S3 e o ADXL345 como introducao a:

- aquisicao de dados;
- aceleracao em tres eixos;
- visualizacao em tempo real;
- relacao entre vibracao mecanica e sinal medido.

## Sequencia sugerida

1. Apresentar a ligacao eletrica do ADXL345.
2. Gravar o firmware no ESP32-S3.
3. Abrir o monitor serial e verificar o IP.
4. Conectar um notebook ou celular na rede do ESP.
5. Abrir a pagina web.
6. Manusear o sensor e observar a variacao dos eixos.
7. Discutir a diferenca entre:
   - eixo alinhado com a gravidade;
   - eixo transversal;
   - movimento quasi-estatico;
   - vibracao induzida.

## Perguntas orientadoras

- Qual eixo apresenta aproximadamente `+1 g` quando apontado para cima?
- O que acontece com a leitura quando o sensor e girado lentamente?
- O que muda quando o sensor e submetido a vibracao?
- Por que existe ruido na medicao?
- Qual a diferenca entre taxa de amostragem do sensor e taxa de atualizacao da pagina?

## Limitacoes desta primeira versao

- nao ha armazenamento persistente;
- nao ha sincronizacao precisa de tempo;
- nao ha processamento espectral;
- o foco e visualizacao simples e entendimento da cadeia de medicao.

## Evolucao natural do projeto

1. Exportar dados em CSV.
2. Aplicar filtros digitais simples.
3. Estimar RMS e pico.
4. Incluir analise no dominio da frequencia.
5. Comparar resposta para diferentes montagens mecanicas.

