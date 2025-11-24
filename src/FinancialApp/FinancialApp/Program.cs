using System;
using System.IO;
using System.Collections.Generic;
using System.Threading.Tasks;
using Reader;
using MarketData;
using ParameterInfo;
using Controler;
using ParameterInfo.JsonUtils;
using Grpc.Net.Client;

public class Program
{
    public async static Task Main(string[] args)
    {
        try
        {
            if (args.Length < 3)
            {
                throw new ArgumentException("Utilisation : FinancialApp.exe <param.json> <marketdata.csv> <outpPath>");
            }

            string jsonFilePath = args[0];
            string csvFilePath = args[1];
            string outPath = args[2];

            if (!File.Exists(jsonFilePath))
            {
                throw new FileNotFoundException($"Fichier JSON introuvable : {jsonFilePath}");
            }

            if (!File.Exists(csvFilePath))
            {
                throw new FileNotFoundException($"Fichier CSV introuvable : {csvFilePath}");
            }

            IDataReader<TestParameters> jsonReader = new jsonReader();
            IDataReader<List<DataFeed>> csvReader = new csvReader();
            TestParameters testParameters = jsonReader.LoadData(jsonFilePath);
            List<DataFeed> dataFeeds = csvReader.LoadData(csvFilePath);

            string serverAddr = "http://localhost:50051";

            var httpHandler = new HttpClientHandler
            {
                // Retourne `true` pour accepter les certificats non valides
                ServerCertificateCustomValidationCallback = HttpClientHandler.DangerousAcceptAnyServerCertificateValidator
            };

            using var channel = GrpcChannel.ForAddress(serverAddr,
                new GrpcChannelOptions { HttpHandler = httpHandler });
            var hedger = new HedgingPortfolio(testParameters, channel);

            List<OutputData> outputDatas = await hedger.Run(dataFeeds);

            using (FileStream fs = File.Create(outPath)) { }
            File.AppendAllText(outPath, JsonIO.ToJson(outputDatas));
            Console.WriteLine("Le fichier de sortie a été généré avec succès : " + outPath);
        }
        catch (ArgumentException ex)
        {
            Console.WriteLine($"Erreur : {ex.Message}");
        }
        catch (FileNotFoundException ex)
        {
            Console.WriteLine($"Erreur : {ex.Message}");
        }
        catch (Exception ex)
        {
            Console.WriteLine($"Une erreur inattendue est survenue : {ex.Message}");
        }
        finally
        {
            Console.WriteLine("Exécution terminée.");
        }
    }
}