using System;
using System.Collections.Generic;
using MarketData;
using ParameterInfo;


namespace Model
{
    public class Portfolio
    {
        public double[] Compo { get; private set; }
        public double WithoutRiskPart { get; private set; }
        public DateTime RebalancingDate { get; private set; }
        public Portfolio(double[] compo, DataFeed dataFeed, double value)
        {
            Compo = compo;
            WithoutRiskPart = value - CalculateRiskPart(dataFeed.SpotList, compo);
            RebalancingDate = dataFeed.Date;
        }

        public double GetPortfolioValue(DataFeed dataFeed, RiskFreeRateProvider riskFreeRate)
        {
            double withoutRiskPart = WithoutRiskPart * riskFreeRate.GetRiskFreeRateAccruedValue(RebalancingDate, dataFeed.Date);

            double riskPart = CalculateRiskPart(dataFeed.SpotList, Compo);

            double portfolioValue = riskPart + withoutRiskPart;

            return portfolioValue;
        }

        public void UpdatePortfolio(double[] compo, DataFeed dataFeed, RiskFreeRateProvider riskFreeRate)
        {
            double portfolioValue = GetPortfolioValue(dataFeed, riskFreeRate);
            Compo = compo;
            WithoutRiskPart = portfolioValue - CalculateRiskPart(dataFeed.SpotList, Compo);
            RebalancingDate = dataFeed.Date;
        }


   
        private double CalculateRiskPart(Dictionary<string, double> underlyingSpots, double[] compo)
        {
            double sum = 0;
            int i = 0;

            foreach (var c in compo)
            {
                string key = underlyingSpots.Keys.ElementAt(i);

                double underlyingDelta = c;
                double underlyingValue;

                if (underlyingSpots.TryGetValue(key, out underlyingValue))
                {
                    sum += (underlyingDelta * underlyingValue);
                }

                i++;
            }
            return sum;
        }
    }

}
