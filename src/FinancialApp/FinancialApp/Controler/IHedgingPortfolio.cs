using MarketData;
using ParameterInfo;
using Model;
using gRPCClient;
using System;
using System.Collections.Generic;
using System.Threading.Tasks;

namespace Controler
{
    public interface IHedgingPortfolio
    {
        PortfolioManager PortfolioManager { get; }
        ClientPricing ClientPricing { get; }
        TestParameters TestParameters { get; }
        RiskFreeRateProvider RiskFreeRate { get; }
        IRebalancingStrategy RebalancingStrategy { get; }
        DateTime currentDate { get; set; }

        Task<List<OutputData>> Run(List<DataFeed> dataFeeds);
    }
}