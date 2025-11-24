using MarketData;
using Grpc.Net.Client;
using GrpcPricing.Protos;
using System.Threading.Channels;

namespace gRPCClient
{
    public class ClientPricing
    {
        public GrpcPricer.GrpcPricerClient Client { get; private set; }
        public double Price { get; private set; }
        public double PriceStdDev { get; private set; }
        public double[] Deltas { get; private set; }
        public double[] DeltasStdDev { get; private set; }

        public ClientPricing(GrpcChannel channel)
        {
            Client = new GrpcPricer.GrpcPricerClient(channel);
            Price = 0;
            PriceStdDev = 0;
        }

        public async Task<PricingOutput> PriceAndDeltas(List<DataFeed> past, bool monitoringDateReached, double time)
        {
            var input = ConvertToPricingInput(past, monitoringDateReached, time);
            PricingOutput output = await Client.PriceAndDeltasAsync(input);
            return output;
        }

        private PricingInput ConvertToPricingInput(List<DataFeed> past, bool monitoringDateReached, double time)
        {
            PricingInput input = new PricingInput();
            foreach (var p in past)
            {
                PastLines pastLines = new PastLines();
                foreach (double price in p.SpotList.Values.ToArray())
                {
                    pastLines.Value.Add(price);
                }
                input.Past.Add(pastLines);
            }
            input.MonitoringDateReached = monitoringDateReached;
            input.Time = time;
            return input;
        }

        public async Task GetPriceAndDeltasAsync(List<DataFeed> past, bool monitoringDateReached, double time)
        {
            PricingOutput output = await PriceAndDeltas(past, monitoringDateReached, time);
            Price = output.Price;
            PriceStdDev = output.PriceStdDev;
            Deltas = output.Deltas.ToArray();
            DeltasStdDev = output.DeltasStdDev.ToArray();
        }
    }
}
