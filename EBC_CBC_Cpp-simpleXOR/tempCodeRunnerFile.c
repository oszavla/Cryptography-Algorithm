/* FD1D_1.1.C. 1D FDTD simulation in free space */
# include <math.h>
# include <stdlib.h>
# include <stdio.h>
# define KE 200

main ()
{
    float ex[KE],hy[KE];
    float cb[KE],ca[KE],cc[KE];
    int n,k,kc,ke,kstart,NSTEPS;
    float ddx,dt,T,eps0,epsilon,mu,sigma,eaf;
    float freq_in;
    float t0,spread,pulse,pi;
    FILE *fp;
    float ex_low_m1,ex_low_m2,ex_high_m1,ex_high_m2;

    ddx = .01;      /* Cells size */
    dt =ddx/6e8;    /* Time steps */
    eps0=8.854187817e-12;
    pi=3.141529;

    /* Initialize to free space */
    for ( int k=1; k < KE; k++ )
        { 
        ex[k] = 0.; 
        hy[k] = 0.;
        ca[k] = 1.;
        cb[k] = .5;
        }

        printf( "Medium starts at --> ");
        scanf("%d", &kstart);
        printf( "Conductivity  --> ");
        scanf("%f", &sigma);
        eaf = dt*sigma/(2*eps0);
        
        
        /* Printing these parameters */
        printf("kstart = %d    \n", kstart);
        printf("sigma (S/m) = %6.2f \n", sigma);
        printf("eaf = %8.4f \n", eaf);

        for ( k=kstart; k <= KE; k++ ) 
        {
            ca[k] = (1. - eaf)/(1 + eaf); 
            cb[k] = .5*(1 + eaf);
        }

        for ( k=1; k <= KE; k++ )
        { printf( "%2d %4.2f %4.2f \n",k,ca[k],cb[k]); } /* %4.2f cc[k]*/

        kc = KE/2;
        t0 = 40.0;
        spread = 12;
        T = 0;
        NSTEPS = 1;

    /* Main part of the program */
    while ( NSTEPS > 0 ) {
        printf( "NSTEPS --> ");
        scanf("%d", &NSTEPS);
        printf("%d \n", NSTEPS);
        n= 0;
        for ( n=1; n <=NSTEPS ; n++)
        {
            T = T + 1;
            /* Main FDTD Loop */
            /* Calculate the Ex field */
            for ( k=1; k < KE; k++ )
            { ex[k] = ca[k]*ex[k] + cb[k]* ( hy[k-1] - hy[k] ) ; }

            /* Put a Gaussian pulse at the low end*/
            pulse = exp(-.5*(pow((t0-T)/spread,2.0) ));
            ex[5] = ex[5] + pulse;
            printf( "%5.1f %6.2f %6.2f\n",T,pulse,ex[5]);

            /* Absorbing Boundary Conditions */
            ex[0] = ex_low_m2;
            ex_low_m2 = ex_low_m1;
            ex_low_m1 = ex[1];

            ex[KE-1] = ex_high_m2;
            ex_high_m2 = ex_high_m1;
            ex_high_m1 = ex[KE-2];

            /* Calculate the Hy field */
            for ( k=0; k < KE-1; k++ )
            { hy[k] = hy[k] + .5*( ex[k] - ex[k+1] ) ;} 
        }
            //End of the Main FDTD Loop

            /* At the end of the calculation, print out
            the Ex and Hy fields */

            for ( k=1; k <= KE; k++ )
            { printf( "%3d %6.2f %6.2f\n",k,ex[k],hy[k]); }
            
            /* Write the E field out to a file "Ex" */
            fp=fopen( "Ex","w");
            for ( k=1; k <= KE; k++)

            { fprintf( fp," %6.2f \n",ex[k]);}
            fclose(fp);

            /* Write the H field out to a file "Hy" */
            fp=fopen( "Hy","w");
            for ( k=1; k <= KE; k++ )
            { fprintf( fp," %6.2f \n",hy[k]); }
            fclose(fp);

            printf( "T = %5.0f\n",T);
    } 
}
            