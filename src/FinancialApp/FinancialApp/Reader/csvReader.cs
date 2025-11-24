using System;
using System.IO;
using System.Collections.Generic;
using MarketData;



namespace Reader
{

    public class csvReader : IDataReader<List<MarketData.DataFeed>>
    {
        public List<MarketData.DataFeed> LoadData(string csvFilePath)
        {
            return MarketData.MarketDataReader.ReadDataFeeds(csvFilePath);
        }

    }
}