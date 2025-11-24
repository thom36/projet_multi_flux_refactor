using MarketData;
using ParameterInfo;
using Model;
using gRPCClient;
using TimeHandler;
using Grpc.Net.Client;

namespace Controler
{
    public class HedgingPortfolio : IHedgingPortfolio
    {
        public PortfolioManager PortfolioManager { get; private set; }
        public ClientPricing ClientPricing { get; private set; }
        public TestParameters TestParameters { get; private set; }
        public RiskFreeRateProvider RiskFreeRate { get; private set; }
        public IRebalancingStrategy RebalancingStrategy { get; private set; }

        public List<DateTime> DateTimes { get; }
        public DateTime currentDate { get; set; }
        private List<DataFeed> past;

        public HedgingPortfolio(TestParameters testParameters, GrpcChannel channel)
        {
            TestParameters = testParameters;
            currentDate = testParameters.PayoffDescription.CreationDate;
            ClientPricing = new ClientPricing(channel);
            RebalancingStrategy = new FixedIntervalRebalancing(testParameters.RebalancingOracleDescription.Period);
            past = new List<DataFeed>();
            double riskFreeRate = TestParameters.AssetDescription.CurrencyRates[TestParameters.AssetDescription.DomesticCurrencyId];
            RiskFreeRate = new RiskFreeRateProvider(riskFreeRate);
        }

        public async Task<List<OutputData>> Run(List<DataFeed> dataFeeds)
        {
            List<OutputData> outPutDatas = new List<OutputData>();

            var dataFeed = dataFeeds[0];
            GetPast(dataFeeds);
            await ClientPricing.GetPriceAndDeltasAsync(past, TestParameters.PayoffDescription.PaymentDates.Contains(currentDate), ConvertDateToDouble());

            OutputData outputData = genOutputData(ClientPricing, currentDate, ClientPricing.Price);
            outPutDatas.Add(outputData);
            var initialPortfolio = new Portfolio(ClientPricing.Deltas, dataFeed, outputData.Value);
            PortfolioManager = new PortfolioManager(initialPortfolio);

            for (int t = 1; t < dataFeeds.Count; t++)
            {
                currentDate = dataFeeds[t].Date;

                if (RebalancingStrategy.IsRebalancingTime(t))
                {
                    dataFeed = dataFeeds[t];
                    GetPast(dataFeeds);
                    await ClientPricing.GetPriceAndDeltasAsync(past, TestParameters.PayoffDescription.PaymentDates.Contains(currentDate), ConvertDateToDouble());

                    PortfolioManager.UpdatePortfolio(ClientPricing.Deltas, dataFeed, RiskFreeRate);
                    double portfolioValue = PortfolioManager.GetPortfolioValue(dataFeed, RiskFreeRate);

                    outputData = genOutputData(ClientPricing, currentDate, portfolioValue);
                    outPutDatas.Add(outputData);
                }
            }
            return outPutDatas;
        }

        private OutputData genOutputData(ClientPricing res, DateTime date, double portfoliotValue)
        {
            var outputData = new OutputData()
            {
                Price = res.Price,
                Date = date,
                PriceStdDev = res.PriceStdDev,
                Deltas = res.Deltas,
                DeltasStdDev = res.DeltasStdDev,
                Value = portfoliotValue
            };
            return outputData;
        }

        public void GetPast(List<DataFeed> dataFeeds)
        {
            past.Clear();
            foreach (var df in dataFeeds)
            {
                if (df.Date < currentDate)
                {
                    if (TestParameters.PayoffDescription.PaymentDates.Contains(df.Date))
                    {
                        past.Add(df);
                    }
                }
                else if (df.Date == currentDate)
                {
                    past.Add(df);
                }
            }
        }

        public double ConvertDateToDouble()
        {
            MathDateConverter converter = new MathDateConverter(TestParameters.NumberOfDaysInOneYear);
            double dateInDouble = converter.ConvertToMathDistance(TestParameters.PayoffDescription.CreationDate, currentDate);
            return dateInDouble;
        }
    }
}