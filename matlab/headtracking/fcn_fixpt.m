%auto-generated
%#codegen
function delta_q_gyro = fcn_fixpt(g_x, g_y, g_z, dt)
    fm = get_fimath();
    dt = fi(dt, 0, 32, 28, fm);
    g_x = fi(g_x, 1, 32, 25, fm);
    g_y = fi(g_y, 1, 32, 25, fm);
    g_z = fi(g_z, 1, 32, 25, fm);

    delta_q_gyro    = fi(zeros(4,1), 1, 32, 30, fm);
    delta_q_gyro(1) = 1;
    w2 = fi(g_x^2 + g_y^2 + g_z^2, 0, 32, 20, fm);
    w_betrag = fi(sqrt(w2), 0, 32, 26, fm);
    if w_betrag < fi(1e-3, 0, 16, 25, fm)
        return;
    end
    
    w_x = fi(fi_div(g_x, w_betrag), 1, 32, 30, fm);
    w_y = fi(fi_div(g_y, w_betrag), 1, 32, 30, fm);
    w_z = fi(fi_div(g_z, w_betrag), 1, 32, 30, fm);
    
    theta = fi(w_betrag * dt, 0, 32, 32, fm);
    s = fi(cordicsin(fi_div_by_shift(theta, 1)), 0, 32, 33, fm);
    
    delta_q_gyro(1) = cordiccos(fi_div_by_shift(theta, 1));
    delta_q_gyro(2) = w_x * s;
    delta_q_gyro(3) = w_y * s;
    delta_q_gyro(4) = w_z * s;
end



function ntype = divideType(a,b)
    coder.inline( 'always' );
    nt1 = numerictype( a );
    nt2 = numerictype( b );
    maxFL = max( [ min( nt1.WordLength, nt1.FractionLength ), min( nt2.WordLength, nt2.FractionLength ) ] );
    FL = max( maxFL, 24 );
    extraBits = (FL - maxFL);
    WL = nt1.WordLength + nt2.WordLength;
    WL = min( WL, 124 );
    if (WL + extraBits)<64
        ntype = numerictype( nt1.Signed || nt2.Signed, WL + extraBits, FL );
    else
        ntype = numerictype( nt1.Signed || nt2.Signed, WL, FL );
    end
end


function c = fi_div(a,b)
    coder.inline( 'always' );
    a1 = fi( a, 'RoundMode', 'fix' );
    b1 = fi( b, 'RoundMode', 'fix' );
    nType = divideType( a1, b1 );
    if isfi( a ) && isfi( b ) && isscalar( b )
        c1 = divide( nType, a1, b1 );
        c = fi( c1, numerictype( c1 ), fimath( a ) );
    else
        c = fi( a / b, nType );
    end
end


function y = fi_div_by_shift(a,shift_len)
    coder.inline( 'always' );
    if isfi( a )
        nt = numerictype( a );
        fm = fimath( a );
        nt_bs = numerictype( nt.Signed, nt.WordLength + shift_len, nt.FractionLength + shift_len );
        y = bitsra( fi( a, nt_bs, fm ), shift_len );
    else
        y = a / 2 ^ shift_len;
    end
end

function fm = get_fimath()
	fm = fimath('RoundingMethod', 'Nearest',...
	     'OverflowAction', 'Saturate',...
	     'ProductMode','FullPrecision',...
	     'SumMode','FullPrecision');
end
